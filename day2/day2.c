#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int decode(char const * c) {
	char const decoder[6] = "roygbv";
	for (size_t i = 0; i < 6; i++) {
		if (*c == decoder[i]) return i;
	}
	printf("robot walking to bad position\n");
	exit(1);
}

int rainbow_cmp(void const * a, void const * b) {
	return decode((char const *) b) - decode((char const *) a);
}

int main(int argc, char * argv[]) {
	FILE * input_file = fopen(argv[1], "r");
	char buf[2048];
	unsigned long input[2048];
	fgets(buf, 2048, input_file);
	size_t len = strnlen(buf, 2048);
	buf[--len] = '\0';
	unsigned int walk_total = 0;
	unsigned int pos = 0;

#ifdef PART2
	// mergesort only works on data sizeof >= ptr...
	qsort(buf, len, sizeof(char), rainbow_cmp);
	size_t best_transition_index = 0;
	unsigned int best_transition = 6;
	for (int i = 0; i < len; i++) {
		unsigned int transition = decode(buf + i);
			if (transition < best_transition) {
				best_transition = transition;
				best_transition_index = i;
			}
			if (transition == 0) break;
	}
	char buf2[len];
	for (int i = 0; i < len; i++) {
		buf2[i] = buf[(i + best_transition_index) % len];
	}
	memcpy(buf, buf2, len);
#ifdef DEBUG2
	for (int i = 0; i < len; i++) {
		printf("%c", buf2[i]);
	}
	printf("\n");
#endif
#endif
	for (char * c = buf; *c; c++) {
		unsigned int new_pos = decode(c);
		unsigned int delta = new_pos > pos ? new_pos - pos : new_pos + 6 - pos;
		walk_total += delta;
		pos = new_pos;
#ifdef DEBUG
		printf("start %u, walkadd %u, total %u\n", pos, new_pos, walk_total);
#endif
	}
	printf("Robot walking %u steps\n", walk_total);
}

