#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct board {
	size_t w;
	size_t h;
	char* data;
	size_t size;
};
void
free_board (struct board* in)
{
	if(in->data == NULL) { return; }
	free(in->data);
}
void
board_add (struct board* in, char c)
{
	++in->size;
	in->data = realloc(in->data, in->size);
	assert(in->data != NULL);
	in->data[in->size - 1] = c;
}
struct board
make_board (const char* file_path)
{
	struct board out = {0, 0, NULL, 0};
	FILE* f = fopen(file_path, "r");
	assert(f != NULL);

	while(1) {
		int c = fgetc(f);
		if(c == EOF) { break; }
		if(c == '\n') { ++out.h; continue; }
		if(c == '.') { board_add(&out, '0'); }
		else if(c == '@') { board_add(&out, '1'); }
	}
	out.w = out.size / out.h;
	assert(out.w == out.h);
	
	fclose(f);
	return out;
}
char
at (struct board* b, ssize_t x, ssize_t y)
{
	if((x < 0 || x >= b->w) || (y < 0 || y >= b->h)) {
		return '0';
	}
	return b->data[x + y * b->w];
}
char*
at_ref (struct board* b, ssize_t x, ssize_t y)
{
	if((x < 0 || x >= b->w) || (y < 0 || y >= b->h)) {
		return NULL;
	}
	return &(b->data[x + y * b->w]);
}
bool
can_pickup (struct board* b, ssize_t x, ssize_t y)
{
	assert(x >= 0 && x < b->w);
	assert(y >= 0 && y < b->h);
	if(at(b, x, y) == '0') { return false; }

	int count = 0;
	for(int i = -1; i <= 1; ++i) {
		for(int j = -1; j <= 1; ++j) {
			if(i == 0 && j == 0) { continue; }
			if(at(b, x + i, y + j) != '0') { ++count; }
		}
	}
	*at_ref(b, x, y) = count + '1';

	return count < 4;
}
size_t
removable (struct board* b)
{
	size_t cnt = 0;
	for(size_t y = 0; y < b->h; ++y) {
		for(size_t x = 0; x < b->w; ++x) {
			if(can_pickup(b, x, y)) { ++cnt; }
		}
	}
	return cnt;
}
void
reduce_surroundings(struct board* b, ssize_t x, ssize_t y)
{
	for(int i = -1; i <= 1; ++i) {
		for(int j = -1; j <= 1; ++j) {
			if(i == 0 && j == 0) { continue; }
			auto p = at_ref(b, x + i, y + j);
			if(p != NULL && *p != '0') { (*p)--; }
		}
	}
}
size_t
removee (struct board* b)
{
	size_t cnt = 0;
	for(size_t y = 0; y < b->h; ++y) {
		for(size_t x = 0; x < b->w; ++x) {
			char* c = at_ref(b, x, y);
			if(*c == '0') { continue; }
			if(*c < '5') {
				*c = '0';
				reduce_surroundings(b, x, y);
				++cnt;
			}
		}
	}
	return cnt;
}

void
run (const char* file_path)
{
	struct board b = make_board(file_path);
	size_t s_cnt = removable(&b);
	size_t g_cnt = 0;
	while(1) {
		size_t x = removee(&b);
		g_cnt += x;
		if(x == 0) { break; }
	}
	printf("Removable(s): %lu\n", s_cnt);
	printf("Removed(g): %lu\n", g_cnt);
	free_board(&b);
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
