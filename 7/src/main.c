#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

size_t
init (FILE* f, size_t** p)
{
	size_t i_max = 0;
	size_t i_start = 0;
	for(int c = fgetc(f); c != '\n'; c = fgetc(f)) {
		if(c == 'S') { i_start = i_max; }
		++i_max;
	}
	*p = calloc(i_max, sizeof(size_t));
	(*p)[i_start] = 1;
	return i_max;
}

void
run (const char* file_path)
{
	FILE* f = fopen(file_path, "r");
	assert(f != NULL);

	size_t s_splits = 0,
				 g_splits = 1;

	size_t* p = NULL;
	size_t i_max = init(f, &p),
				 i = 0;
	int c;
loop:
	switch(c = fgetc(f)) {
	case EOF: break;
	case '\n': i = 0; goto loop;
	case '^':
		if(i > 0) { p[i - 1] += p[i]; }
		if(i < i_max - 1) { p[i + 1] += p[i]; }
		s_splits += (p[i] > 0);
		g_splits += p[i];
		p[i] = 0;
	default:
		++i;
		goto loop;
	}
	fclose(f);
	free(p);
	printf("Splits(s): %ld\n", s_splits);
	printf("Splits(g): %ld\n", g_splits);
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
