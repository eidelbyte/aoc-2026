#include <stdlib.h>
#include <stdio.h>

int long_cmp(void const * a, void const * b) {
	return *(unsigned long const *)b - *(unsigned long const *)a;
}

int main(int argc, char * argv[]) {
	FILE * input_file = fopen(argv[1], "r");
	char buf[2048];
	unsigned long input[2048];
	size_t len = 0;
	char * end;
	while (fgets(buf, 2048, input_file)) {
		input[len++] = strtoul(buf, &end, 10);
	}
	mergesort(input, len, sizeof(long), long_cmp);
#ifdef DEBUG
	for (int i = 0; i < len; i++) {
		printf("%lu ", input[i]);
	}
	printf("\n");
#endif
	unsigned long popularity[2048][2] = {0};
	size_t popularity_len = 0;

	unsigned long streak = 1;
	unsigned long value = input[0];
	for (size_t i = 1; i < len; i++) {
		if (input[i] == value)
			streak++;
		else {
			popularity[popularity_len][0] = streak;
			popularity[popularity_len++][1] = value;
			streak = 1;
			value = input[i];
		}
	}
	if (value != input[len]) {
		popularity[popularity_len][0] = streak;
		popularity[popularity_len++][1] = value;
	}

	mergesort(popularity, popularity_len, 2 * sizeof(unsigned long), long_cmp);

#ifdef DEBUG
	printf("streak<>value\n");
	for (int i = 0; i < popularity_len; i++) {
		printf("%lu<>%lu\n", popularity[i][0], popularity[i][1]);
	}
#endif

	unsigned long total = 1;
	for (size_t i = 0; i < 3; i++) {
		printf("%lu<>%lu ", popularity[i][0], popularity[i][1]);
		total *= popularity[i][1];
	}
	printf(": (most popular) %lu\n", total);

	total = 1;
	for (size_t i = 1; i <= 3; i++) {
		printf("%lu<>%lu ", popularity[popularity_len - i][0], popularity[popularity_len - i][1]);
		total *= popularity[popularity_len - i][1];
	}
	printf(": (least popular) %lu\n", total);
}
