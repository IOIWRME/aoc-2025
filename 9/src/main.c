#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct {
	ssize_t x;
	ssize_t y;
} point;
typedef struct {
	point* data;
	size_t size;
	size_t cap;
} point_list;
void
point_list_add (point_list* p, point q)
{
	if(p->size >= p->cap) {
		p->cap = (p->cap == 0) ? 1 : (p->cap * 2);
		p->data = realloc(p->data, sizeof(point)*(p->cap));
	}
	p->data[p->size++] = q;
}
#define ABS(x) ((x) < 0 ? -(x) : (x))
#define MAX(x,y) ((x) > (y) ? (x) : (y))
#define MIN(x,y) ((x) < (y) ? (x) : (y))
bool
intersects (size_t rx, size_t ry, size_t rdx, size_t rdy, size_t ex, size_t ey, size_t edx, size_t edy)
{
	if(edy == 0) {
		return (ry < ey && ey < ry + rdy) && (rx < ex + edx && ex < rx + rdx);
	}
	return (rx < ex && ex < rx + rdx) && (ry < ey + edy && ey < ry + rdy);
}
bool
test_border (point_list* points, size_t rx, size_t ry, size_t rdx, size_t rdy)
{
	for(size_t k = 0; k < points->size; ++k) {
		size_t idx = (k == points->size - 1) ? 0 : k + 1;
		size_t ex = MIN(points->data[k].x, points->data[idx].x);
		size_t ey = MIN(points->data[k].y, points->data[idx].y);
		size_t edx = ABS(points->data[k].x - points->data[idx].x);
		size_t edy = ABS(points->data[k].y - points->data[idx].y);
		if(intersects(rx, ry, rdx, rdy, ex, ey, edx, edy)) {
			return false;
		}
	}
	return true;
}


void
run (const char* file_path)
{
	point_list points = {};
	FILE* f = fopen(file_path, "r");
	point p = {0,0};
	while(fscanf(f, "%ld,%ld\n", &p.x, &p.y) == 2) {
		point_list_add(&points, p);
	}
	size_t area1 = 0;
	size_t area2 = 0;
	for(size_t i = 0; i < points.size; ++i) {
		for(size_t j = i + 1; j < points.size; ++j) {
			if(i == j) { continue; }
			size_t rx = MIN(points.data[i].x, points.data[j].x);
			size_t ry = MIN(points.data[i].y, points.data[j].y);
			size_t rdx = ABS(points.data[j].x - points.data[i].x);
			size_t rdy = ABS(points.data[j].y - points.data[i].y);

			size_t a = (rdx + 1)*(rdy + 1);
			area1 = MAX(area1, a);
			if(a > area2 && test_border(&points, rx, ry, rdx, rdy)) {
				area2 = a;
			}
		}
	}
	printf("Area1: %lu\n", area1);
	printf("Area2: %lu\n", area2);
	free(points.data);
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
