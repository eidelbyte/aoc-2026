#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

enum square_e {
	NO = 0,
	ENO_COLS = -1,
	ENO_ROWS = -2,
};

bool square_march(char buf[2048][2048], size_t const r, size_t const rows, size_t const c, size_t const cols, size_t const rise, size_t const run) {
	int
		rru = r + run,
		cri = c + rise,
		rrr = r + run + rise,
		crr = c + rise - run,
		rri = r + rise,
		cru = c - run;

	if (rru >= rows || cri >= cols || crr < 0 || crr >= cols || rri >= rows || cru < 0)  return false;

	return buf[r][c] == '#'
		&& buf[r + run][c + rise] == '#'
		&& buf[r + run + rise][c + rise - run] == '#'
		&& buf[r + rise][c - run] == '#'
		;;
	
}

enum square_e square(char buf[2048][2048], size_t const row, size_t const rows, size_t const col, size_t const cols, size_t const window) {
	int total_rotated_squares = 0;
	if (row + window >= rows) return ENO_ROWS;
#ifdef PART2
	for (int w = 0; w < window; w++) {
		total_rotated_squares += square_march(buf, row, rows, col, cols, window - w, w);
	}
# else
	if (col + window >= cols) return ENO_COLS;
	total_rotated_squares += (buf[row][col] == '#'
		&& buf[row][col + window] == '#'
		&& buf[row + window][col] == '#'
		&& buf[row + window][col + window] == '#');
#endif
	 return total_rotated_squares;
}

int main(int argc, char * argv[]) {
	FILE * input_file = fopen(argv[1], "r");
	char buf[2048][2048];
	unsigned long input[2048];
	size_t rows;
	while (fgets(buf[rows++], 2048, input_file) && rows <= 2048);
	size_t cols = strnlen(buf[0], 2048);
	printf("rows: %lu, cols: %lu\n", --rows, --cols);
	size_t window_max = rows < cols ? rows : cols;

#ifdef DEBUG
	for (size_t r = 0; r < rows; r++) {
		for (size_t c = 0; c < cols; c++) {
			printf("%c", buf[r][c]);
		}
		printf("\n");
	}
	printf("\n\n");
#endif

	unsigned int total = 0;
	for (size_t w = 1; w < window_max; w++) {
		for (size_t r = 0; r < rows; r++) {
			bool eno_row = false;
			for (size_t c = 0; c < cols; c++) {
				enum square_e s_e = square(buf, r, rows, c, cols, w);
				switch (s_e) {
					case NO:
						break;
					case ENO_COLS:
						break;
					case ENO_ROWS:
						eno_row = true;
						break;
					default:
						total += (unsigned int) s_e;
						break;
				}
			}
			if (eno_row) break;
		}
	}
	printf("num squares: %u\n", total);
}
