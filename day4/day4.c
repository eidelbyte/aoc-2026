#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#ifdef PART2
#define MAXLEN 256 * 4096
#else
#define MAXLEN 256
#endif

unsigned int decode(char const c) {
	char const decoder[7] = "?roygbv";
	for (size_t i = 0; i < 7; i++) {
		if (c == decoder[i]) return i;
	}
	printf("bad barcode element\n");
	exit(1);
}

unsigned char encode(unsigned int const i) {
	return "?roygbv"[i];
}

unsigned int colors(char * buf, unsigned int const width) {
	unsigned int participation[7] = {0};
	unsigned int total = 0;
	for(unsigned int i = 0; i < width; i++) {
		participation[decode(buf[i])] = 1;
	}
	for (int i = 1; i < 7; i++) {
		total += participation[i];
	}
	return total ? total : 1;
}

unsigned int create_guess(char const * const row, unsigned int const pessimistic_len, unsigned int const row_len, char * const guess) {
	for (unsigned int period = pessimistic_len; period < row_len; period++) {
		bool bad_period = false;
		for (unsigned int t = 0; t < period; t++) {
			unsigned int color = 0;
			for (size_t idx = t; idx < row_len; idx += period) {
				unsigned int ri = decode(row[idx]);
				if (!color && ri) color = ri;
				else if (color && ri && color != ri) {
					bad_period = true;
					break;
				}
			}
			if (bad_period) break;
			else guess[t] = encode(color);
		}
		if (!bad_period) {
			printf("period: %u guess -> %.*s\n", period, period, guess);
			return period;
		}
	}
	return row_len;
}

void validate_guess(char const * const buf, unsigned int const buf_len, char const * const guess, unsigned int const guess_period) {
	for (unsigned int i = 0; i < buf_len; i++) {
		if (decode(buf[i]) && buf[i] != guess[i % guess_period]) {
			printf("Bad idx: %u, %c<>%c\n", i, buf[i], guess[i % guess_period]);
			return;
		}
	}
}

int main(int argc, char * argv[]) {
	FILE * input_file = fopen(argv[1], "r");
	char buf[4096][256];
	size_t rows = 0;
	while (fgets(buf[rows++], 256, input_file) && rows <= 4096);
	printf("rows: %lu\n", --rows);
#ifdef PART2
	char buf2[4096 * 256];
	char * curs = buf2;
	for (size_t r = 0; r < rows; r++) {
		unsigned int const width = strnlen(buf[r], 256) - 1;
		memcpy(curs, buf[r], width);
		curs += width;
	}
	*curs++ = '\n';
	*curs = 0;
	rows = 1;
#ifdef DEBUG
	printf("buf2: %s\n", buf2);
#endif
#endif
	unsigned int total = 0;
	for (size_t r = 0; r < rows; r++) {
#ifndef PART2
		char * const row = buf[r];
#else
		char * const row = buf2;
#endif
		unsigned int const width = strnlen(row, MAXLEN) - 1;
		unsigned int const pessimistic_len = colors(row, width);
		char guess[width];
		unsigned int const guess_len = create_guess(row, pessimistic_len, width, guess);
#ifdef DEBUG
		validate_guess(row, width, guess, guess_len);
		printf("Guess %.*s > %u (pessimism: %u)\n\n", width, row, guess_len, pessimistic_len);
#endif
		total += guess_len;
	}
	printf("Total: %u\n", total);
	return 0;
}
