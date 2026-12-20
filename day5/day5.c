#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#define MAX_NUMS 10000

unsigned int oct(unsigned int i) {
	unsigned int ret = 0;
	unsigned int radix = 1;
	unsigned int pow = 1;
	while (radix < i) {
		radix *= 8;
		pow *= 10;
	}
	while (i) {
		unsigned int i_quo = i / radix;
		ret += i_quo * pow;
		i -= i_quo * radix;
		pow /= 10;
		radix /= 8;
	}
	return ret;
}

unsigned int x2y(unsigned int i, unsigned int const x, unsigned int const y) {
	unsigned int ret = 0;
	unsigned int pow = 1;
	if (!i && !x) {
		return y;
	}
	while (i) {
		unsigned int ii = i % 10;
		if (ii == x) ii = y;
		ret += ii * pow;
		pow *= 10;
		i /= 10;
	}
	return ret;
}

unsigned int zero2five(unsigned int const i) { return x2y(i, 0, 5); }
unsigned int one2nine(unsigned int const i)  { return x2y(i, 1, 9); }
unsigned int btn6(unsigned int const i)      { return i * 10 + 6;   }
unsigned int times8(unsigned int const i)    { return i * 8;        }
unsigned int btn9(unsigned int const i)      { return i * 10 + 9;   }
unsigned int bksp(unsigned int const i)      { return i / 10;       }
unsigned int times9(unsigned int const i)    { return i * 9;        }
unsigned int div3(unsigned int const i)      { return i / 3;        }
unsigned int div2(unsigned int const i)      { return i / 2;        }

unsigned int noop(unsigned int const i)      { return i;            }

typedef unsigned int(* btn)(unsigned int);
// INPUT: [6] [*8] [9] [oct] [bksp] [*9] [/3] [0->5] [1->9]
// Today's will be embedded input, because that's annoying to parse
#ifndef MOCK
btn const btns[] = {btn6, times8, btn9, oct, bksp, times9, div3, zero2five, one2nine};
char const * const btn_strs[] = {"[6]", "[*8]", "[9]", "[oct]", "[bksp]", "[*9]", "[/3]", "[0->5]", "[1->9]"};
#else
btn const btns[] = {bksp, oct, one2nine, div2, times9, btn9};
char const * const btn_strs[] = {"[bksp]", "[oct]", "[1->9]", "[/2]", "[*9]", "[9]"};
#endif
size_t const num_buttons = sizeof(btns) / sizeof(btn);

size_t recurse(unsigned int i, unsigned int * rs, size_t rs_len, signed int depth) {
	if (rs_len >= MAX_NUMS) { printf("TOO MANY NUMBERS\n"); exit(1); }
#ifdef PART2
	if (i / 10000) return rs_len;
#endif
#ifdef DEBUG
	printf("-> %u", i);
#endif
	bool seen = false;
	for (size_t rs_i = 0; rs_i < rs_len; rs_i++) {
		if (rs[rs_i] == i) {
#ifdef DEBUG
			printf("\n");
#endif
			seen = true;
			if (depth < 0)
				return rs_len;
		}
	}
#ifdef DEBUG	
	printf(" !!\n");
#endif
	if (!seen) rs[rs_len++] = i;
	if (depth == 0) return rs_len;
	for (size_t b = 0; b < num_buttons; b++) {
#ifdef DEBUG
		for (size_t t = 0; t  < 3 - depth; t++) {
			printf("  ");
		}
		printf("%s", btn_strs[b]);
#endif
		rs_len = recurse(btns[b](i), rs, rs_len, depth - 1);
	}
	return rs_len;
}

int main(void) {
#ifdef DEBUG
	printf("%u one2nine %u\n", 121316, one2nine(121316));
	printf("%u zero2five %u\n", 12006, zero2five(12006));
	printf("%u zero2five %u\n", 0, zero2five(0));
	printf("%u oct %u oct %u\n", 123, oct(123), oct(oct(123)));
#endif

	unsigned long total = 0;
	unsigned int ret_cells[MAX_NUMS];

	signed int max_depth = 3;
#ifdef PART2
	max_depth = -1;
#endif

	size_t ret_len = recurse(0, ret_cells, 0, max_depth);
	for (size_t i = 0; i < ret_len; i++) {
		total += ret_cells[i];
	}
	printf("Total: %lu\n", total);
	return 0;
}
