#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

typedef struct {
	ssize_t x;
	ssize_t y;
	ssize_t z;
} coord;
size_t
sqr (size_t a)
{
	return a * a;
}
size_t
coord_get_sqdist (coord a, coord b)
{
	return sqr(b.x - a.x) + sqr(b.y - a.y) + sqr(b.z - a.z);
}
typedef struct {
	void* data;
	size_t size;
	size_t cap;
} generic_list;
void
g_list_grow (void* _p, size_t n)
{
	generic_list* p = (generic_list*)_p;
	if(p->size >= p->cap) {
		p->cap = (p->cap == 0) ? 1 : p->cap * 2;
		p->data = realloc(p->data, p->cap * n);
		assert(p->data != NULL);
	}
}
void
g_list_add (void* _p, void* d, size_t n)
{
	generic_list* p = (generic_list*)_p;
	g_list_grow(p, n);
	memcpy(p->data + (p->size++ * n), d, n);
}
void
g_list_free (void* _p)
{
	generic_list* p = (generic_list*)_p;
	if(p->data != NULL) {
		free(p->data);
		p->data = NULL;
	}
	p->size = 0;
	p->cap = 0;
}
typedef struct {
	coord* data;
	size_t size;
	size_t cap;
} coord_list;
typedef struct {
	size_t dist;
	coord* a;
	coord* b;
} edge;
typedef struct {
	edge* data;
	size_t size;
	size_t cap;
} edge_list;

int
edge_cmp (const void* _a, const void* _b)
{
	size_t a = ((const edge*)_a)->dist;
	size_t b = ((const edge*)_b)->dist;
	return (a > b) - (a < b);
}
void
edge_list_add (edge_list* p, edge c)
{
	g_list_add(p, &c, sizeof(edge));
}

void
coord_list_add (coord_list* p, coord c)
{
	g_list_add(p, &c, sizeof(coord));
}
typedef struct circuit circuit;
struct circuit {
	size_t* parent;
	size_t* size;
//	edge_list* e;
	coord_list* e;
};
circuit
circuit_init (coord_list* e)
{
	circuit out = {
		.parent = malloc(sizeof(size_t)*e->size),
		.size = malloc(sizeof(size_t)*e->size),
		.e = e
	};
	for(size_t i = 0; i < e->size; ++i) {
		out.parent[i] = i;
		out.size[i] = 1;
	}
	return out;
}
void
circuit_free (circuit* c)
{
	free(c->parent);
	free(c->size);
}
size_t
circuit_find (circuit* c, size_t n)
{
	if(c->parent[n] == n) {
		return n;
	}
	return (c->parent[n] = circuit_find(c, c->parent[n]));
}
bool
circuit_unite (circuit* c, edge e)//, size_t a, size_t b)
{
	size_t a = e.a - c->e->data;
	size_t b = e.b - c->e->data;
	size_t x = circuit_find(c, a);
	size_t y = circuit_find(c, b);
	if(x == y) {
		return false;
	}
	if(c->size[x] < c->size[y]) {
		size_t tmp = x;
		x = y;
		y = tmp;
	}
	c->parent[y] = x;
	c->size[x] += c->size[y];
	return true;
}
bool
circuit_all_one (circuit* c)
{
	size_t p = circuit_find(c, c->parent[0]);
	for(size_t i = 1; i < c->e->size; ++i) {
		size_t q = circuit_find(c, c->parent[i]);
		if(p != q) {
			return false;
		}
	}
	return true;
}


coord_list
read_input (const char* file_path)
{
	FILE* f = fopen(file_path, "r");
	assert(f != NULL);

	coord_list out = {};
	coord xyz = {};
	while(fscanf(f, "%lu,%lu,%lu\n", &xyz.x, &xyz.y, &xyz.z) == 3) {
		coord_list_add(&out, xyz);
	}
	fclose(f);
	return out;
}

void
run (const char* file_path)
{
	coord_list coords = read_input(file_path);
	edge_list edges = {};

	for(size_t i = 0; i < coords.size; ++i) {
		for(size_t j = i + 1; j < coords.size; ++j) {
			edge e = {
				.dist = coord_get_sqdist(coords.data[i], coords.data[j]),
				.a = &coords.data[i],
				.b = &coords.data[j],
			};
			edge_list_add(&edges, e);
		}
	}
	qsort(edges.data, edges.size, sizeof(edge), &edge_cmp);
	size_t l[3] = {0};
	circuit c = circuit_init(&coords);
	for(size_t i = 0; i < edges.size; ++i) {
		if(i == 1000) {
			for(size_t j = 0; j < c.e->size; ++j) {
				for(size_t k = 0; k < 3; ++k) {
					if(l[k] < c.size[j]) {
						if(k != 2) { l[k + 1] = l[k]; }
						l[k] = c.size[j];
						break;
					}
				}
			}
			printf("p1 ready: %lu\n", l[0] * l[1] * l[2]);
		}
		bool b = circuit_unite(&c, edges.data[i]);
		if(b && circuit_all_one(&c)) {
			printf("p2 ready: %lu\n", edges.data[i].a->x * edges.data[i].b->x);
			break;
		}
	}
	circuit_free(&c);
	g_list_free(&edges);
	g_list_free(&coords);
}

#include <time.h>
void
timeit (const char* file_path)
{
	clock_t st, et;
	double elapsed;
	st = clock();

	run(file_path);

	et = clock();
	elapsed = (double) (et - st) / CLOCKS_PER_SEC;
	printf("[%s] \033[32mExecution Time: %lfms\033[0m\n", file_path, elapsed * 1000);
}
int
main (int argc, char** argv)
{
	assert(argc > 1);
	for(int i = 1; i < argc; ++i) {
		timeit(argv[i]);
	}
	return 0;
}
