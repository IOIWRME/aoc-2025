#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>


typedef struct {
	uint64_t* data;
	size_t size;
	size_t cap;
} int_list;
void
int_list_add (int_list* p, uint64_t n)
{
	if(p->size >= p->cap) {
		p->cap = (p->cap == 0) ? 1 : 2*p->cap;
		p->data = realloc(p->data, sizeof(uint64_t)*p->cap);
	}
	p->data[p->size++] = n;
}
void
int_list_free (int_list* p)
{
	if(p->data != NULL) {
		free(p->data);
		p->data = NULL;
	}
	p->cap = 0;
	p->size = 0;
}
typedef struct {
	int64_t code;
	int_list connections;
} device;
uint64_t
build_code (int64_t in, char c)
{
	return (in << 8) | c;
}
uint64_t you = ('y' << 16) | ('o' << 8) | ('u');
uint64_t out = ('o' << 16) | ('u' << 8) | ('t');
uint64_t fft = ('f' << 16) | ('f' << 8) | ('t');
uint64_t dac = ('d' << 16) | ('a' << 8) | ('c');
uint64_t svr = ('s' << 16) | ('v' << 8) | ('r');

uint64_t
read_code (FILE* f)
{
	uint64_t code = 0;
	code = build_code(code, fgetc(f));
	code = build_code(code, fgetc(f));
	code = build_code(code, fgetc(f));
	return code;
}

device
read_device (FILE* f)
{
	device out = {
		.code = 0,
		.connections = {
			.data = NULL,
			.size = 0,
			.cap = 0
		}
	};
	out.code = read_code(f);
	assert(fgetc(f) == ':');
	assert(fgetc(f) == ' ');
	while(1) {
		int c = fgetc(f);
		if(c == '\n') {
			break;
		}
		if(c != ' ') {
			ungetc(c, f);
		}
		int_list_add(&out.connections, read_code(f));
	}
	return out;
}
device*
find_device (device* list, size_t size, int64_t code)
{
	for(size_t i = 0; i < size; ++i)
		if(list[i].code == code)
			return &(list[i]);
	return NULL;
}
uint64_t
walk_to (device* in, device* in_list, size_t in_size)
{
	uint64_t n = 0;
	for(size_t i = 0; i < in->connections.size; ++i) {
		if(in->connections.data[i] == out) { n++; continue; }
		device *p = find_device(in_list, in_size, in->connections.data[i]);
		if(p == NULL) { continue; }
		n += walk_to(p, in_list, in_size);
	}
	return n;
}
uint64_t
walk_to2 (device* in, device* in_list, size_t in_size, int_list* v, bool d, bool f)
{
	if(in->code == dac) { d = true; }
	if(in->code == fft) { f = true; }
	uint64_t code = in->code | (((uint8_t)((d << 1) | f)) << 24);
	for(size_t i = 0; i < v->size; ++i) {
		if(v->data[i] == code) {
			return v->data[i + 1];
		}
	}
	int_list_add(v, code);
	int_list_add(v, 0);
	uint64_t n = 0;
	for(size_t i = 0; i < in->connections.size; ++i) {
		if(in->connections.data[i] == out && d && f) { n++; continue; }
		device *p = find_device(in_list, in_size, in->connections.data[i]);
		if(p == NULL) { continue; }
		n += walk_to2(p, in_list, in_size, v, d, f);
	}
	for(size_t i = 0; i < v->size; ++i) {
		if(v->data[i] == code) {
			v->data[i + 1] = n;
			break;
		}
	}
	return n;
}

void
run (const char* file_path)
{
	FILE* f = fopen(file_path, "r");
	assert(f != NULL);

	device* d_list = NULL;
	size_t d_list_size = 0;

	while(1) {
		int c = fgetc(f);
		if(c == EOF) { break; }
		ungetc(c, f);
		++d_list_size;
		d_list = realloc(d_list, sizeof(device)*(d_list_size));
		d_list[d_list_size - 1] = read_device(f);
	}
	device* you_dev = find_device(d_list, d_list_size, you);
	device* svr_dev = find_device(d_list, d_list_size, svr);

	int_list v = {
		.data = NULL,
		.size = 0,
		.cap = 0
	};

	assert(you_dev != NULL);
	assert(svr_dev != NULL);
	printf("%lu paths from 'you' to 'out'\n",
			walk_to(you_dev, d_list, d_list_size));
	printf("%lu paths from 'svr' to 'out'\n",
			walk_to2(svr_dev, d_list, d_list_size, &v, false, false));
	int_list_free(&v);
	free(d_list);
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
