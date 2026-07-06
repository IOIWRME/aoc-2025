#include <assert.h>
#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


size_t
pow_10 (size_t n)
{
	size_t out = 1;
	for(size_t i = 0; i < n; ++i) out *= 10;
	return out;
}

struct repeat_num {
	size_t n;
	size_t i;
	size_t i_max;
	size_t base;
	size_t num;
};
struct repeat_num
make_repeat (size_t sections, size_t digits_per_section)
{
	struct repeat_num out;
	out.n = digits_per_section;
	out.i = pow_10(out.n - 1);
	out.i_max = pow_10(out.n) - 1;
	out.base = 0;
	out.num = 0;
	for(size_t i = 0; i < sections; ++i) {
		out.base += pow_10(i * out.n);
		out.num += pow_10(out.n*(i+1) - 1);
	}
	return out;
}
void
repeat_make_invalid (struct repeat_num* r)
{
	r->n = 0;
}
bool
repeat_invalid (struct repeat_num* r)
{
	return r->n == 0;
}
size_t
repeat_inc (struct repeat_num* r)
{
	if(r->i >= r->i_max) {
		repeat_make_invalid(r);
		return 0;
	}
	++r->i;
	r->num += r->base;
	return r->num;
}

struct range {
	size_t lower;
	size_t upper;
	size_t ld;
	size_t ud;
};
bool
find_first_repeat_in_range (struct repeat_num* rn, struct range r)
{
	for(size_t i = rn->num; i < r.lower; i = repeat_inc(rn)) {
		if(repeat_invalid(rn)) { return false; }
	}
	if(rn->num > r.upper) {
		repeat_make_invalid(rn);
		return false;
	}
	return true;
}

size_t s_acc = 0;
size_t g_acc = 0;
bool
check_div_by(size_t n, size_t d, size_t len)
{
	if(len % d != 0) { return false; }
	size_t sub_len = len / d;
	size_t mod = pow_10(sub_len);
	
	size_t patt_val = n % mod;
	n /= mod;
	for(size_t i = 1; i < d; ++i) {
		if(n % mod != patt_val) {
			return false;
		}
		n /= mod;
	}
	return true;
}

void
gen_repeats_on_primes (struct range r, size_t len)
{
	int primes[] = { 2, 3, 5, 7 }; // 2^64 has 20 digits
	for(int i = 0; i < sizeof(primes) / sizeof(int); ++i) {
		if((len % primes[i]) != 0) { continue; }

		size_t digits_per_section = len / primes[i];
		if(digits_per_section == 0) { continue; }
		struct repeat_num rn = make_repeat(primes[i], digits_per_section);
		if(!find_first_repeat_in_range(&rn, r)) { continue; }

		for(size_t n = rn.num; !repeat_invalid(&rn) && n <= r.upper; n = repeat_inc(&rn)) {
			switch(primes[i]) {
			case 2:
				s_acc += n; g_acc += n;
				break;
			case 3:
				if(!check_div_by(n, 2, len)) { g_acc += n; }
				break;
			case 5:
				if(!check_div_by(n, 2, len) && !check_div_by(n, 3, len)) { g_acc += n; }
				break;
			case 7:
				if(!check_div_by(n, 2, len)) { g_acc += n; }
				break;
			}
		}
	}
}
void
gen_repeats_on_primes2 (struct range r, size_t len1, size_t len2)
{
	size_t i = len1;
	size_t l = r.lower;
	for(; i < len2; ++i) {
		struct range lower = {l, pow_10(i) - 1};
		gen_repeats_on_primes(lower, i);
		l = lower.upper+1;
	}
	--i;
	struct range upper = {pow_10(i), r.upper};
	gen_repeats_on_primes(upper, len2);
}
void
sum_of_repeats_in_range (struct range r)
{
	if(r.ld != r.ud) {
		gen_repeats_on_primes2(r, r.ld, r.ud);
	} else {
		gen_repeats_on_primes(r, r.ld);
	}
}
void
read_num (FILE* f, size_t* out, size_t* out_d)
{
	int c;
	for(c = fgetc(f); isdigit(c); c = fgetc(f)) {
		*out *= 10;
		*out += c - '0';
		(*out_d)++;
	}
	ungetc(c, f);
}
void
run (const char* file_path)
{
	FILE* f = fopen(file_path, "r");
	assert(f != NULL);

	for(int c = 1; c != EOF && c != '\n'; c = fgetc(f)) {
		struct range tmp = {0, 0, 0, 0};
		read_num(f, &tmp.lower, &tmp.ld);
		assert(fgetc(f) == '-');
		read_num(f, &tmp.upper, &tmp.ud);
		sum_of_repeats_in_range(tmp);
	}

	printf("Sum of repeats (Half Only)(s): %lu\n", s_acc);
	printf("Sum of repeats (ALL)(g): %lu\n", g_acc);
	s_acc = 0;
	g_acc = 0;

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
