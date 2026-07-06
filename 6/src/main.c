#include <assert.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

struct problem {
	size_t* data;
	size_t size;
	size_t cap;
};
void
make_problem (struct problem* p)
{
	p->data = NULL;
	p->size = 0;
	p->cap = 0;
}
void
problem_add (struct problem* p, size_t n)
{
	if(p->size >= p->cap) {
		if(p->cap == 0) {
			p->cap = 1;
		} else {
			p->cap *= 2;
		}
		p->data = realloc(p->data, p->cap*sizeof(size_t));
		assert(p->data != NULL);
	}
	p->data[p->size++] = n;
}
size_t
problem_op_mul (struct problem* p)
{
	size_t out = 1;
	for(size_t i = 0; i < p->size; ++i) {
		out *= p->data[i];
	}
	return out;
}
size_t
problem_op_add (struct problem* p)
{
	size_t out = 0;
	for(size_t i = 0; i < p->size; ++i) {
		out += p->data[i];
	}
	return out;
}
void
problem_destroy (struct problem* p)
{
	if(p->data != NULL) {
		free(p->data);
	}
	p->data = NULL;
	p->size = 0;
	p->cap = 0;
}
struct p_list {
	struct problem* p;
	size_t size;
	size_t cap;
};
void
make_p_list (struct p_list* p)
{
	p->p = NULL;
	p->size = 0;
	p->cap = 0;
}
void
p_list_add (struct p_list* l, struct problem p)
{
	if(l->size >= l->cap) {
		if(l->cap == 0) {
			l->cap = 1;
		} else {
			l->cap *= 2;
		}
		l->p = realloc(l->p, l->cap*sizeof(struct problem));
		assert(l->p != NULL);
	}
	l->p[l->size++] = p;
}
void
p_list_destroy (struct p_list* p)
{
	if(p->p != NULL) {
		for(size_t i = 0; i < p->size; ++i) {
			problem_destroy(p->p);
		}
		free(p->p);
	}
	p->p = NULL;
	p->size = 0;
	p->cap = 0;
}

void
run (const char* file_path)
{
	FILE* f = fopen(file_path, "r");
	assert(f != NULL);
	struct p_list l1;
	struct p_list l2;
	struct problem p1;
	struct problem p2;
	make_p_list(&l1);
	make_p_list(&l2);
	make_problem(&p1);
	make_problem(&p2);

	while(1) {
		int c = fgetc(f);
		if(c == '*' || c == '+') { ungetc(c, f); break; }
	}
	size_t s = 0;
	while(1) {
		int c = fgetc(f);
		if(c == '\n' || c == EOF) {
			while(s-- > 0) {
				problem_add(&p2, 0);
			}
			p_list_add(&l1, p1);
			p_list_add(&l2, p2);
			make_problem(&p1);
			make_problem(&p2);
			break;
		}
		if(s != 0 && (c == '*' || c == '+')) {
			while(s-- > 1) {
				problem_add(&p2, 0);
			}
			p_list_add(&l1, p1);
			p_list_add(&l2, p2);
			make_problem(&p1);
			make_problem(&p2);
			s = 1;
			continue;
		}
		++s;
	}
	rewind(f);
	assert(l1.size == l2.size);

	for(size_t i = 0; true;) {
		int c = fgetc(f);
		if(c == '\n') {
			c = fgetc(f);
			ungetc(c, f);
			if(c == '*' || c == '+') { break; }
			i = 0;
			continue;
		}
		if(i == 0 || isdigit(c)) {
			ungetc(c, f);
		}
		size_t n = 0;
		for(size_t j = 0; j < l2.p[i].size; ++j) {
			c = fgetc(f);
			if(isdigit(c)) {
				n *= 10;
				n += c - '0';
				l2.p[i].data[j] *= 10;
				l2.p[i].data[j] += c - '0';
			} else {
			}
		}
		problem_add(&l1.p[i], n);
		++i;
	}

	size_t total_s = 0;
	size_t total_g = 0;
	for(size_t i = 0; true;) {
		int c = fgetc(f);
		if(c == '\n') { break; }
		if(isspace(c)) { continue; }
		if(c == '+') {
			total_s += problem_op_add(&(l1.p[i]));
			total_g += problem_op_add(&(l2.p[i++]));
			assert(i <= l1.size);
		} else if(c == '*') {
			total_s += problem_op_mul(&(l1.p[i]));
			total_g += problem_op_mul(&(l2.p[i++]));
			assert(i <= l1.size);
		} else {
			assert(0);
		}
	}
	printf("Total(s): %lu\n", total_s);
	printf("Total(g): %lu\n", total_g);

	p_list_destroy(&l1);
	p_list_destroy(&l2);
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
