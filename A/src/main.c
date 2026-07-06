#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>

#define ABS(x) ((x)<0 ? (-x) : x)
#define MIN(x,y) ((x)<(y) ? (x) : (y))
#define MAX(x,y) ((x)<(y) ? (y) : (x))

size_t
gcd (size_t a, size_t b)
{
	size_t r = a % b;
	if(r == 0) { return b; }
	return gcd(b, r);
}

typedef struct {
	int* data;
	size_t size;
	size_t cap;
} int_list;
void
int_list_add (int_list* b, int n)
{
	if(b->size >= b->cap) {
		b->cap = (b->cap == 0) ? 1 : (b->cap * 2);
		b->data = realloc(b->data, sizeof(int)*b->cap);
		assert(b->data != 0);
	}
	b->data[b->size++] = n;
}
int
int_list_find (int_list* p, int needle)
{
	for(size_t i = 0; i < p->size; ++i) {
		if(p->data[i] == needle) { return i; }
	}
	return -1;
}
void
int_list_remove (int_list* p, size_t i)
{
	if(i < p->size - 1) {
		memmove(p->data + i, p->data + i + 1, (p->size - 1 - i)*sizeof(int));
	}
	--p->size;
	return;
}
void
int_list_free (int_list* p)
{
	if(p->data != NULL) {
		free(p->data);
		p->data = NULL;
	}
	p->size = 0;
	p->cap = 0;
}
typedef struct {
	int* data;
	size_t rows;
	size_t cols;
} mat;
mat
mat_create (size_t r, size_t c)
{
	mat out = {.data = NULL, .rows = r, .cols = c};
	if(r > 0 && c > 0) {
		out.data = calloc(r*c, sizeof(int));
	}
	return out;
}
int
mat_at (mat* m, size_t r, size_t c)
{
	return m->data[(r * m->cols) + c];
}
int*
mat_row (mat* m, size_t r)
{
	return m->data + (r * m->cols);
}
void
mat_set (mat* m, size_t r, size_t c, int n)
{
	m->data[(r * m->cols) + c] = n;
}
size_t
mat_find_pivot (mat* m, size_t r)
{
	for(size_t c = 0; c < m->cols - 1; ++c) {
		if(mat_at(m, r, c) != 0) { return c; }
	}
	return -1;
}
void
mat_row_swap (mat* m, size_t r1, size_t r2)
{
	assert(r1 < m->rows && r2 < m->rows);
	if(r1 == r2) { return; }
	int* tmp = malloc(sizeof(int)*m->cols);
	int* a = mat_row(m, r1);
	int* b = mat_row(m, r2);
	memcpy(tmp, a, m->cols*sizeof(int));
	memcpy(a, b, m->cols*sizeof(int));
	memcpy(b, tmp, m->cols*sizeof(int));
	free(tmp);
}
void
mat_row_neg (mat* m, size_t r)
{
	assert(r < m->rows);
	int* a = mat_row(m, r);
	for(size_t i = 0; i < m->cols; ++i) {
		a[i] = -a[i];
	}
}
void
mat_row_scale (mat* m, size_t r, int s)
{
	assert(r < m->rows);
	int* a = mat_row(m, r);
	for(size_t i = 0; i < m->cols; ++i) {
		a[i] *= s;
	}
}
void
mat_row_divide (mat* m, size_t r, int s)
{
	assert(r < m->rows);
	int* a = mat_row(m, r);
	for(size_t i = 0; i < m->cols; ++i) {
		a[i] /= s;
	}
}
void
mat_row_add (mat* m, size_t r1, int k, size_t r2)
{
	assert(r1 < m->rows && r2 < m->rows);
	int* a = mat_row(m, r1);
	int* b = mat_row(m, r2);
	for(size_t i = 0; i < m->cols; ++i) {
		b[i] += a[i]*k;
	}
}
void
mat_row_append (mat* m, int* buf)
{
	++m->rows;
	m->data = realloc(m->data, sizeof(int)*(m->rows * m->cols));
	memcpy(mat_row(m, m->rows - 1), buf, sizeof(int)*m->cols);
}
bool
mat_triangular (mat* m)
{
	for(size_t r = 0; r < m->rows; ++r) {
		size_t c = mat_find_pivot(m, r);
		if(c == -1) { continue; }
		for(size_t i = r + 1; i < m->rows; ++i) {
			if(mat_at(m, i, c) != 0) { return false; }
		}
	}
	return true;
}
void
mat_sort_by_pivot (mat* m)
{
	for(size_t r1 = 0; r1 < m->rows; ++r1) {
		size_t c = mat_find_pivot(m, r1);
		size_t row_swap = SIZE_MAX;
		for(size_t r2 = r1 + 1; r2 < m->rows; ++r2) {
			size_t c2 = mat_find_pivot(m, r2);
			if(c2 == -1) { continue; }
			if(c == -1 || c2 < c) {
				c = c2;
				row_swap = r2;
			}
		}
		if(row_swap != SIZE_MAX) {
			mat_row_swap(m, r1, row_swap);
		}
	}
}
void
mat_reduce_eliminate_row (mat* m, size_t r1, int a, size_t r2, int b)
{
	if(b == 0) { return; }
	int s = ((a > 0) == (b > 0)) ? -1 : 1;
	if(ABS(a) != ABS(b)) {
		mat_row_scale(m, r2, ABS(a));
		mat_row_add(m, r1, s*ABS(b), r2);
	} else {
		mat_row_add(m, r1, s, r2);
	}
}
void
mat_reduce_RREF (mat* m)
{
	/* Clear out columns above the pivots*/
	for(size_t r1 = m->rows - 1; r1 != SIZE_MAX; --r1) {
		size_t c = mat_find_pivot(m, r1);
		if(c == SIZE_MAX) { continue; }
		int a = mat_at(m, r1, c);

	/* Fix signs and scale down if possible */
		if(a < 0) { mat_row_neg(m, r1); a = -a; }
		if(a != 1) {
			size_t div = SIZE_MAX;
			for(size_t k = c + 1; k < m->cols; ++k) {
				int b = ABS(mat_at(m, r1, k));
				if(b == 0) { continue; }
				size_t d = gcd(a, b);
				if(d < div) { div = d; }
				if(d == 1) { break; }
			}
			if(div != 1 && div != SIZE_MAX) {
				mat_row_divide(m, r1, div);
				a = mat_at(m, r1, c);
			}
		}
		for(size_t r2 = r1 - 1; r2 != SIZE_MAX; --r2) {
			int b = mat_at(m, r2, c);
			mat_reduce_eliminate_row(m, r1, a, r2, b);
		}

	}
}
void
mat_reduce_REF (mat* m)
{
	/* Clear out columns below the pivots*/
	for(size_t r1 = 0; r1 < m->rows; ++r1) {
		size_t c = mat_find_pivot(m, r1);
		if(c == -1) { continue; }
		int a = mat_at(m, r1, c);
		for(size_t r2 = r1 + 1; r2 < m->rows; ++r2) {
			int b = mat_at(m, r2, c);
			mat_reduce_eliminate_row(m, r1, a, r2, b);
		}
	}
}
void
mat_reduce (mat* m)
{
	mat_reduce_REF(m);
	mat_sort_by_pivot(m);
	mat_reduce_RREF(m);
}
int_list
mat_free_vars (mat* m)
{
	int_list out = {
		.data = NULL, .size = 0, .cap = 0
	};
	for(size_t r = 0; r < m->rows; ++r) {
		size_t p = mat_find_pivot(m, r);
		if(p == -1) { continue; }
		for(size_t c = p + 1; c < m->cols - 1; ++c) {
			if(mat_at(m, r, c) != 0) {
				if(int_list_find(&out, c) == -1) {
					int_list_add(&out, c);
				}
			}
		}
	}
	return out;
}
void
mat_free (mat* m)
{
	if(m->data != NULL) {
		free(m->data);
		m->data = NULL;
	}
	m->rows = 0;
	m->cols = 0;
}
void
Fourier_Motzkin_Elim (mat* m)
{
	if(m->cols == 2) {
		for(size_t r = 2; r < m->rows; ++r) {
			int y = mat_at(m, r, 0);
			if(y == 0) { continue; }
			int x = mat_at(m, r, 1);
			int t = x / y;
			if(y < 0) {
				t = MAX(t, mat_at(m, 0, 1));
				mat_set(m, 0, 1, -ABS(t));
			} else {
				assert(x > 0);
				t = MIN(t, mat_at(m, 1, 1));
				mat_set(m, 1, 1, t);
			}
		}
	} else {
		int* tmp = malloc((m->cols-1)*sizeof(int));
		for(size_t c = 0; c < m->cols - 1; ++c) {
			mat new = mat_create(2*(m->cols - 2), m->cols - 1);
			for(size_t i = 0; i < new.rows / 2; ++i) {
				mat_set(&new, 2*i, i, -1);
				mat_set(&new, 2*i + 1, i, 1);
				mat_set(&new, 2*i + 1, new.cols - 1, INT_MAX);
			}
			for(size_t r = 0; r < m->rows; ++r) {
				int M = mat_at(m, r, c);
				if(mat_at(m, r, m->cols - 1) == INT_MAX) {
					continue;
				}
				if(M == 0) {
					for(size_t k = 0; k < c; ++k) {
						tmp[k] = mat_at(m, r, k);
					}
					for(size_t k = c + 1; k < m->cols; ++k) {
						tmp[k - 1] = mat_at(m, r, k);
					}
					mat_row_append(&new, tmp);
				} else {
					for(size_t r1 = r + 1; r1 < m->rows; ++r1) {
						int N = mat_at(m, r1, c);
						if(N == 0) { continue; }
						if((N < 0) != (M < 0)) {
							int* a = mat_row(m, r);
							int* b = mat_row(m, r1);
							bool is_zero = true;
							for(size_t k = 0; k < c; ++k) {
								tmp[k] = a[k]*ABS(N) + b[k]*ABS(M);
								if(tmp[k] != 0) { is_zero = false; }
							}
							for(size_t k = c + 1; k < m->cols; ++k) {
								tmp[k - 1] = a[k]*ABS(N) + b[k]*ABS(M);
								if(tmp[k - 1] != 0) { is_zero = false; }
							}
							if(!is_zero) {
								mat_row_append(&new, tmp);
							}
						}
					}
				}
			}
			Fourier_Motzkin_Elim(&new);
			for(size_t k = 0; k < c; ++k) {
				int old_glb = ABS(mat_at(m,    2*k,     m->cols  - 1));
				int new_glb = ABS(mat_at(&new, 2*k,     new.cols - 1));
				int old_lub = mat_at(m,        2*k + 1, m->cols  - 1);
				int new_lub = mat_at(&new,     2*k + 1, new.cols - 1);
				mat_set(m, 2*k,     m->cols - 1, -MAX(old_glb, new_glb));
				mat_set(m, 2*k + 1, m->cols - 1,  MIN(old_lub, new_lub));
			}
			for(size_t k = c + 1; k < m->cols - 1; ++k) {
				int old_glb = ABS(mat_at(m,    2* k,          m->cols  - 1));
				int new_glb = ABS(mat_at(&new, 2*(k - 1),     new.cols - 1));
				int old_lub = mat_at(m,        2* k + 1,      m->cols  - 1);
				int new_lub = mat_at(&new,     2*(k - 1) + 1, new.cols - 1);
				mat_set(m, 2*k,     m->cols - 1, -MAX(old_glb, new_glb));
				mat_set(m, 2*k + 1, m->cols - 1,  MIN(old_lub, new_lub));
			}
			mat_free(&new);
		}
		free(tmp);
	}
}
mat
build_ineq_matrix (mat* m, int_list* free_vars)
{
	size_t ROWS = 2*free_vars->size;
	for(size_t K = 0; K < m->rows; ++K) {
		int p = mat_find_pivot(m, K);
		if(p == -1) { continue; }
		++ROWS;
	}
	size_t COLS = free_vars->size + 1;
	mat ineq = mat_create(ROWS, COLS);
	for(size_t K = 0; K < free_vars->size; ++K) {
		mat_set(&ineq, 2*K, K, -1);
		mat_set(&ineq, 2*K + 1, K, 1);
		mat_set(&ineq, 2*K + 1, ineq.cols - 1, INT_MAX);
	}
	for(size_t K = 0; K < free_vars->size; ++K) {
		for(size_t r = 0; r < m->rows; ++r) {
			int p = mat_find_pivot(m, r);
			if(p == -1) { continue; }
			mat_set(&ineq, r + 2*(COLS - 1), K, mat_at(m, r, free_vars->data[K]));
			mat_set(&ineq, r + 2*(COLS - 1), ineq.cols - 1, mat_at(m, r, m->cols - 1));
		}
	}
	Fourier_Motzkin_Elim(&ineq);
	return ineq;
}
typedef struct {
	int coeff;
	int constant;
	int* vars;
	size_t n_vars;
	size_t vars_cap;
} dep;

dep
mat_find_dep (mat* m, int_list* free_vars, size_t r)
{
	assert(r < m->rows);
	dep out = {
		.coeff = 1,
		.constant = 0,
		.vars = NULL,
		.n_vars = 0,
		.vars_cap = 0
	};
	int p = mat_find_pivot(m, r);
	if(p == -1) { return out; }
	out.coeff = mat_at(m, r, p);
	out.constant = mat_at(m, r, m->cols - 1);
	out.vars = calloc(free_vars->size, sizeof(int));
	out.vars_cap = free_vars->size;
	for(size_t c = p + 1; c < m->cols - 1; ++c) {
		int f = int_list_find(free_vars, c);
		if(f != -1 && mat_at(m, r, c) != 0) {
			out.vars[f] = mat_at(m, r, c);
			out.n_vars++;
		}
	}
	if(out.n_vars == 0) {
		free(out.vars);
		out.vars = NULL;
		out.vars_cap = 0;
	}
	return out;
}
size_t
mat_remove_deps (mat* m, int_list* free_vars)
{
	size_t total = 0;
again:
	for(size_t r = 0; r < m->rows; ++r) {
		int p = mat_find_pivot(m, r);
		if(p == -1) { continue; }
		dep d = mat_find_dep(m, free_vars, r);
		if(d.constant == 0) {
			size_t n_pos = 0;
			for(size_t i = 0; i < d.vars_cap; ++i) {
				if(d.vars[i] < 0) { goto skip; }
				if(d.vars[i] > 0) { ++n_pos; }
			}
			if(n_pos == 0) { goto skip; }
			for(size_t i = 0; i < d.vars_cap; ++i) {
				if(d.vars[i] != 0) {
					for(size_t j = 0; j < m->rows; ++j) {
						mat_set(m, j, free_vars->data[i], 0);
					}
					int_list_remove(free_vars, i);
					memset(mat_row(m, r), 0, sizeof(int)*m->cols);
				}
			}
			goto again;
		}
skip:
		if(d.vars == NULL) {
			assert(d.constant % d.coeff == 0);
			total += (d.constant / d.coeff);
			memset(mat_row(m, r), 0, sizeof(int)*m->cols);
		}
	}
	if(free_vars->size != 0) {
		mat_sort_by_pivot(m);
	}
	return total;
}
typedef struct {
	size_t current;
	size_t min;
	size_t max;
} free_var;
typedef struct {
	dep* deps;
	size_t n_deps;
	free_var* vars;
	size_t n_free;
} eq;

eq
get_eq (mat* m, mat* ineq, int_list* free_vars)
{
	eq out = {
		.deps = NULL,
		.n_deps = 0,
		.vars = NULL,
		.n_free = free_vars->size
	};
	out.vars = calloc(out.n_free, sizeof(free_var));
	for(size_t i = 0; i < out.n_free; ++i) {
		out.vars[i].min = -mat_at(ineq, 2*i,    ineq->cols - 1);
		out.vars[i].current = out.vars[i].min;
		out.vars[i].max = mat_at(ineq, 2*i + 1, ineq->cols - 1);
	}
	for(size_t r = 0; r < m->rows; ++r) {
		size_t p = mat_find_pivot(m, r);
		if(p == -1) { break; }
		dep d = mat_find_dep (m, free_vars, r);
		out.n_deps++;
		out.deps = realloc(out.deps, sizeof(dep)*out.n_deps);
		out.deps[out.n_deps - 1] = d;
	}
	return out;
}
bool
eq_step (eq* e)
{
	for(size_t i = 0; i < e->n_free; ++i) {
		if(++e->vars[i].current <= e->vars[i].max) { return false; }
		e->vars[i].current = e->vars[i].min;
	}
	return true;
}
size_t
eq_get_total (eq* e)
{
	size_t total = SIZE_MAX;
	do {
		size_t t = 0;
		for(size_t i = 0; i < e->n_free; ++i) { t += e->vars[i].current; }
		for(size_t i = 0; i < e->n_deps; ++i) {
			int k = e->deps[i].constant;
			int c = e->deps[i].coeff;
			for(size_t j = 0; j < e->n_free; ++j) {
				if(e->deps[i].vars[j] == 0) { continue; }
				k -= e->deps[i].vars[j] * e->vars[j].current;
			}
			if(k < 0 || k % c != 0) { goto skip; }
			t += k / c;
		}
		if(t < total) { total = t; }
skip:
	} while(!eq_step(e));
	return total;
}

size_t
lights (int t, size_t i, int_list I)
{
	if(i >= I.size) { return 0; }
	size_t out = SIZE_MAX;
	for(size_t j = i; j < I.size; ++j) {
		int W = t ^ I.data[j];
		if(W == 0) {
			return 1;
		}
		size_t tmp = lights(W, j + 1, I);
		if(tmp > 0 && tmp < out) {
			out = tmp;
		}
	}
	if(out == SIZE_MAX) {
		return 0;
	}
	return out + 1;
}

int read_indicator (FILE* f, size_t* n_bits);
void read_buttons (FILE* f, size_t ROWS, int_list* p1, mat* p2);
void read_jolts (FILE* f, mat* m);

void
run (const char* file_path)
{
	FILE* f = fopen(file_path, "r");
	size_t p1 = 0;
	size_t p2 = 0;
	while(1) {
		int indicator;
		int_list b;
		mat m;
		size_t N = 0;
		indicator = read_indicator(f, &N);
		read_buttons(f, N, &b, &m);
		read_jolts(f, &m);

		p1 += lights(indicator, 0, b);

		mat_reduce(&m);
		int_list free_vars = mat_free_vars(&m);
		p2 += mat_remove_deps(&m, &free_vars);
		if(free_vars.size != 0) {
			mat ineq = build_ineq_matrix(&m, &free_vars);
			eq e = get_eq(&m, &ineq, &free_vars);
			mat_free(&ineq);
			p2 += eq_get_total(&e); 
		}

		int_list_free(&free_vars);
		int_list_free(&b);
		mat_free(&m);

		int c = fgetc(f);
		if(c == EOF) { break; }
		if(c == '\n') {
			c = fgetc(f);
			if(c == EOF) { break; }
			ungetc(c, f);
		}
	}
	printf("p1: %lu\n", p1);
	printf("p2: %lu\n", p2);
	fclose(f);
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

int
read_indicator (FILE* f, size_t* n_bits)
{
	int out = 0;
	assert(fgetc(f) == '[');
	for(bool l = true; l;) {
		int c = fgetc(f);
		switch(c) {
		case '.':
			(*n_bits)++;
			break;
		case '#':
			out |= (1 << (*n_bits)++);
			break;
		case ']':
			l = false;
			break;
		default: assert(0);
		}
	}
	assert(fgetc(f) == ' ');
	return out;
}
int
read_digit (FILE* f)
{
	int out = 0;
	while(1) {
		int c = fgetc(f);
		if(!isdigit(c)) {
			ungetc(c, f);
			break;
		}
		out *= 10;
		out += c - '0';
	}
	return out;
}
int
read_button_list (FILE* f, size_t max, int_list* p2)
{
	int out = 0;
	while(1) {
		int n = read_digit(f);
		assert(n < max);
		int_list_add(p2, n);
		out |= (1 << n);
		int c = fgetc(f);
		if(c == ')') { break; }
		assert(c == ',');
	}
	return out;
}

void
read_buttons (FILE* f, size_t ROWS, int_list* p1, mat* p2)
{
	p1->data = NULL;
	p1->size = 0;
	p1->cap = 0;
	int_list tmp = { .data = NULL, .size = 0, .cap = 0 };
	size_t COLS = 1;
	while(1) {
		assert(fgetc(f) == '(');

		int_list_add(p1, read_button_list(f, ROWS, &tmp));
		int_list_add(&tmp, -1);
		++COLS;

		assert(fgetc(f) == ' ');
		int c = fgetc(f);
		ungetc(c, f);
		if(c == '{') { break; }
	}
	*p2 = mat_create(ROWS, COLS);
	size_t c = 0;
	for(size_t i = 0; i < tmp.size; ++i) {
		if(tmp.data[i] == -1) {
			++c;
		} else {
			mat_set(p2, tmp.data[i], c, 1);
		}
	}
	int_list_free(&tmp);
}
void
read_jolts (FILE* f, mat* m)
{
	assert(fgetc(f) == '{');
	size_t i = 0;
	while(1) {
		int n = read_digit(f);
		assert(i < m->rows);
		mat_set(m, i++, m->cols-1, n);
		int c = fgetc(f);
		if(c == '}') { break; }
		assert(c == ',');
	}
}
