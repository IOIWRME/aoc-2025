#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
	size_t width;
	size_t height;
	size_t data[6];
} region;

void
run (const char* file_path)
{
	FILE* f = fopen(file_path, "r");
	assert(f != NULL);
	for(size_t k = 0; k < 6; ++k) {
		int idx;
		assert(fscanf(f, "%d:\n", &idx) == 1);
		for(size_t j = 0; j < 3; ++j) {
			for(size_t i = 0; i < 3; ++i) {
				int c = fgetc(f);
				assert(c == '.' || c == '#');
			}
			assert(fgetc(f) == '\n');
		}
		assert(fgetc(f) == '\n');
	}
	size_t p1 = 0;
	while(1) {
		region r = {0};
		if(fscanf(f, "%lux%lu: %lu %lu %lu %lu %lu %lu\n",
				&r.width,   &r.height,
				&r.data[0], &r.data[1], &r.data[2],
				&r.data[3], &r.data[4], &r.data[5]) < 8) {
			break;
		}
		size_t area = r.width * r.height;
		size_t area3 = 0;
		for(size_t j = 0; j < 6; ++j) {
			area3 += (r.data[j] * 9);
		}
		if(area >= area3) {
			++p1;
		}
	}
	printf("P1: %lu\n", p1);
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
