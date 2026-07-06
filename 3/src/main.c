#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

size_t
find (char* p, size_t p_len, size_t N)
{
	size_t out = 0;
	char* x = p;
	for(size_t i = 0; i < N; ++i) {
		for(char* a = x; (a - p) < p_len - (N - 1 - i); ++a) {
			if(*a > *x) { x = a; }
			if(*x == '9') { break; }
		}
		out += (*x - '0') * pow(10, N - 1 - i);
		++x;
	}
	return out;
}
void
run (const char* file_path)
{
	FILE* f = fopen(file_path, "r");
	assert(f != NULL);

	size_t s_jolts = 0;
	size_t g_jolts = 0;
	char* p = NULL;
	size_t p_len = 0;
	while(1) {
		int c = fgetc(f);
		if(c == EOF) {
			free(p);
			p_len = 0;
			break;
		}
		if(c == '\n') {
			s_jolts += find(p, p_len, 2);
			g_jolts += find(p, p_len, 12);
			free(p);
			p = NULL;
			p_len = 0;
			continue;
		}
		++p_len;
		p = realloc(p, p_len);
		assert(p != NULL);
		p[p_len - 1] = c;
	}
	printf("Total Jolts(s): %lu\n", s_jolts);
	printf("Total Jolts(g): %lu\n", g_jolts);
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
