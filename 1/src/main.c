#include <assert.h>
#include <ctype.h>
#include <stdint.h>
#include <stdio.h>

ssize_t dial = 50;
size_t s_zero = 0;
size_t g_zero = 0;
size_t overflow = 0;

#define ABS(x) ((x) < 0 ? -(x) : (x))

void
move_dial (ssize_t m)
{
	if(m == 0) { return; }
	ssize_t fdial = (((dial + m) % 100)+100)%100;

	size_t c = 0;
	if(m > 0) {
		c = (m+dial) / 100;
	} else if(m < 0) {
		size_t edial = (dial == 0) ? 100 : dial;
		c = (ABS(m) + (100 - edial)) / 100;
	}
	dial = fdial;
	if(g_zero > UINT64_MAX - c) overflow++;
	g_zero += c;
	if(dial == 0) { ++s_zero; }
}
void
run (const char* file_path)
{
	FILE* f = fopen(file_path, "r");
	assert(f != NULL);

	size_t move = 0;
	char dir = 0;

	char internal_buf[1024*256];
	setvbuf(f, internal_buf, _IOFBF, sizeof(internal_buf));
	char buf[4096];
	size_t r;
	while((r = fread(buf, 1, sizeof(buf), f)) > 0) {
		char* p = buf;
		for(size_t i = 0; i < r; ++i) {
			char c = p[i];
			if(c == '\n') {
				move_dial(move * (dir == 'L' ? -1 : 1));
				move = 0;
				continue;
			}
			if(isdigit(c)) {
				move *= 10;
				move += (c - '0');
			} else {
				dir = c;
			}
		}
	}
	printf("Number of zeros(s): %lu\n", s_zero);
	printf("Number of zeros(g): %lu with %lu overflows\n", g_zero, overflow);
	fclose(f);
	s_zero = 0;
	g_zero = 0;
	dial = 50;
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
