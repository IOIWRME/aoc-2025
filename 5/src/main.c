#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

size_t
strtoint (char* s)
{
	size_t out = 0;
	for(size_t i = 0; i < strlen(s); ++i) {
		out *= 10;
		out += s[i] - '0';
	}
	return out;
}

typedef struct {
	size_t lower;
	size_t upper;
} range;

#define MAX(A, B) (((A) > (B)) ? (A) : (B))
#define MIN(A, B) (((A) < (B)) ? (A) : (B))
int
is_in_range (range r, size_t x)
{
	if(x < r.lower) {
		return -1;
	} else if(x > r.upper) {
		return 1;
	} else {
		return 0;
	}
}

typedef struct {
	range* p;
	size_t size;
	size_t cap;
} r_list;

r_list
make_r_list ()
{
	r_list out = {NULL, 0, 0};
	return out;
}
range*
r_list_find (r_list* l, size_t x)
{
	size_t b = 0, e = l->size;
	while(b < e) {
		size_t m = b + (e - b) / 2;
		int c = is_in_range(l->p[m], x);
		if(c == 0) {
			return (l->p) + m;
		} else if(c > 0) {
			b = m + 1;
		} else {
			e = m;
		}
	}
	return NULL;
}
void
r_list_add_str (r_list* l, char* low, char* up)
{
	range rng;
	rng.lower = strtoint(low);
	rng.upper = strtoint(up);

	if(l->size >= l->cap) {
		if(l->cap == 0) {
			l->cap = 1;
		} else {
			l->cap *= 2;
		}
		l->p = realloc(l->p, sizeof(range) * l->cap);
		assert(l->p != NULL);
	}

	size_t i = 0;
	while(i < l->size && l->p[i].upper + 1 < rng.lower) { ++i; }
	while(i < l->size && l->p[i].lower <= rng.upper+1) {
		rng.lower = MIN(l->p[i].lower, rng.lower);
		rng.upper = MAX(l->p[i].upper, rng.upper);
		memmove(l->p + i, l->p + i + 1, (l->size - i - 1)*sizeof(range));
		--l->size;
	}
	memmove(l->p + i + 1, l->p + i, (l->size - i)*sizeof(range));
	l->p[i] = rng;
	++l->size;
}
/*int
r_list_cmp (const void* _a, const void* _b)
{
	size_t a = ((const range*)_a)->lower;
	size_t b = ((const range*)_b)->lower;
	return (a > b) - (a < b);
}
void
r_list_collate(r_list* l)
{
	qsort(l->p, l->size, sizeof(range), &r_list_cmp);
	size_t merged = 0;
	for(size_t i = 0; i < l->size; ++i) {
		if(l->p[i].lower <= l->p[merged].upper + 1) {
			l->p[merged].upper = MAX(l->p[merged].upper, l->p[i].upper);
		} else {
			l->p[++merged] = l->p[i];
		}
	}
	l->size = merged+1;
}*/
void
r_list_free (r_list* l)
{
	if(l->p == NULL) { return; }
	free(l->p);
}

typedef struct {
	size_t* p;
	size_t size;
	size_t cap;
} n_list;

n_list
make_n_list ()
{
	n_list out = {NULL, 0, 0};
	return out;
}
void
n_list_add_str (n_list* l, char* s)
{
	size_t x = strtoint(s);

	if(l->size >= l->cap) {
		if(l->cap == 0) {
			l->cap = 1;
		} else {
			l->cap *= 2;
		}
		l->p = realloc(l->p, sizeof(size_t) * l->cap);
		assert(l->p != NULL);
	}
	l->p[l->size++] = x;
}
void
n_list_free (n_list* l)
{
	if(l->p == NULL) { return; }
	free(l->p);
}

r_list id_list;
n_list ing_list;

char*
find (char* s, char delim)
{
	for(; *s != '\0'; ++s) {
		if(*s == delim) {
			return s;
		}
	}
	return NULL;
}
void
init (const char* file_path)
{
	id_list = make_r_list();
	ing_list = make_n_list();
	FILE* f = fopen(file_path, "r");
	assert(f != NULL);

	while(1) {
		char buf[256];
		char* p = fgets(buf, 255, f);
		if(p == NULL) {
			break;
		}
		if(p[strlen(p) - 1] == '\n') {
			p[strlen(p) - 1] = '\0';
		}
		char* d = find(p, '-');
		if(d != NULL) {
			*(d++) = '\0';
			r_list_add_str(&id_list, p, d);
		} else {
			n_list_add_str(&ing_list, p);
		}
	}

//	r_list_collate(&id_list);

	fclose(f);
}
void
run (const char* file_path)
{
	init(file_path);

	size_t fcount = 0;
	for(size_t i = 0; i < ing_list.size; ++i) {
		fcount += (r_list_find(&id_list, ing_list.p[i]) != NULL) ? 1 : 0;
	}

	size_t idcount = 0;
	for(size_t i = 0; i < id_list.size; ++i) {
		auto r = id_list.p[i];
		idcount += ((r.upper - r.lower) + 1);
	}

	printf("Fresh (s): %lu\n", fcount);
	printf("Ranges : %lu\n", id_list.size);
	printf("ID Count (g): %lu\n", idcount);

	n_list_free(&ing_list);
	r_list_free(&id_list);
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
