#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

struct light_s;

typedef
struct light_s {
	unsigned int val;
	struct light_s * connections[4];
	size_t num_connections;
}
light_t;

unsigned int special_light_vals[4] = {1,2,3,2026};
size_t special_lights[4][2];

light_t * coconnected(light_t * a, light_t * b, light_t * not, light_t * notnot) {
	for (size_t a_c = 0; a_c < 4; a_c++) {
		light_t * c = a->connections[a_c];
		if (c != not && c != notnot)
			for (size_t c_c = 0; c_c < 4; c_c++)
				if (c->connections[c_c] == b) return c;
	}
	return 0;
}

void print_grid(size_t cache_len, light_t *quadrant_cache[cache_len][cache_len]) {
	for (size_t i = 0; i < cache_len; i++) {
		for (size_t j = 0; j < cache_len; j++) {
			printf("%4u ", quadrant_cache[i][j]->val);
		}
		printf("\n\n");
	}
}

void hydrate_middle(size_t cache_len, light_t *quadrant_cache[cache_len][cache_len]) {
	quadrant_cache[1][2] = quadrant_cache[1][1]->connections[0];
	quadrant_cache[2][1] = quadrant_cache[1][1]->connections[1];
	for (size_t i = 1; i < cache_len - 1; i++) {
		for (size_t j = 1; j < cache_len - 1; j++) {
			if (i + j <= 3) continue;
			light_t ** this = quadrant_cache[i] + j;
			light_t * left = quadrant_cache[i][j-1];
			light_t * grandparent = j > 1 ? quadrant_cache[i][j-2] : quadrant_cache
				[i-2][j];
			light_t * diag = quadrant_cache[i-1][j-1];
			light_t * abov = quadrant_cache[i-1][j];
			*this = coconnected(j > 1 ? left : abov, j > 1 ? abov : left, diag, grandparent);
			for (size_t z = 0; z < 4; z++) {
				if ((*this)->val == special_light_vals[z]) {
					special_lights[z][0] = i;
					special_lights[z][1] = j;
				}
			}
		}
	}
}

int main(int argc, char * argv[]) {
	FILE * input_file = fopen(argv[1], "r");
	char buf[2048][36];
	size_t rows = 0;
	while (fgets(buf[rows++], 256, input_file) && rows <= 2048);
	printf("rows: %lu\n", --rows);

	light_t lights[2048];
	light_t default_light = (light_t) {0, {lights, lights, lights, lights}, 0};
	lights[0] = default_light;
	light_t * lights_alloced[2048] = {0};
	light_t * corner = 0;
	size_t num_lights = 1;
	for (size_t row = 0; row < rows; row++) {
		int cursor = 0;
		unsigned int val = 0;
		sscanf(buf[row], "%u%n", &val, &cursor);
		if (!lights_alloced[val]){
			lights_alloced[val] = lights + num_lights++;
			*lights_alloced[val] = default_light;
		}

		light_t * light = lights_alloced[val];
		light->val = val;
		for (size_t c = 0; c < 4; c++) {
			unsigned int conn_val = 0;
			int cursor_delta = 0;
			int scanned = sscanf(buf[row] + cursor, "%*c%u%n", &conn_val, &cursor_delta);
			if (scanned == -1) break;
			cursor += cursor_delta;
			if (!lights_alloced[conn_val]) {
				lights_alloced[conn_val] = lights + num_lights++;
				*lights_alloced[conn_val] = default_light;
			}
			light_t * that_light = lights_alloced[conn_val];
			that_light->val = conn_val;
			that_light->connections[that_light->num_connections++] = light;
			light->connections[light->num_connections++] = that_light;
		}
	}
	for (size_t l = 0; l < num_lights; l++) {
		if (lights[l].num_connections == 2) {
			corner = lights + l;
			break;
		}
	}

	size_t side_halflen = sqrt(num_lights) + 2;
	light_t * quadrant_cache[side_halflen][side_halflen];
	for (size_t i = 0; i < side_halflen; i++) {
		for (size_t j = 0; j < side_halflen; j++) {
			quadrant_cache[i][j] = lights;
		}
	}
	quadrant_cache[1][1] = corner;
	
	hydrate_middle(side_halflen, quadrant_cache);
#ifdef DEBUG
	print_grid(side_halflen, quadrant_cache);
#endif
	printf("Middle: %u\n", quadrant_cache[side_halflen/2][side_halflen/2]->val);

	//The light with ID 1 goes at coordinates 47,30.
	//The light with ID 2 goes at coordinates 29,59.
	//The light with ID 3 goes at coordinates 56,35.
	//https://math.stackexchange.com/questions/2314083/construct-an-affine-transformation-of-a-plane-given-the-images-of-three-points
	//Affine Maps
	//T(x,y)=(ax+by+c,dx+ey+f)
	//A′1=aA1+bA2+c
	//A′2=dA1+eA2+f
	//B′1=aB1+bB2+c
	//B′2=dB1+eB2+f
	//C′1=aC1+bC2+c
	//C′2=dC1+eC2+f
	float A1 = special_lights[0][0], A2 = special_lights[0][1];
	float B1 = special_lights[1][0], B2 = special_lights[1][1];
	float C1 = special_lights[2][0], C2 = special_lights[2][1];
	float A1p = 47, A2p = 30;
	float B1p = 29, B2p = 59;
	float C1p = 56, C2p = 35;
	float wA = B1*C2 - B2*C1;
	float wB = C1*A2 - C2*A1;
	float wC = A1*B2 - A2*B1;
	float wABC = (wA + wB + wC);
	float pA = B2 - C2;
	float pB = C2 - A2;
	float pC = A2 - B2;

	float qA = C1 - B1;
	float qB = A1 - C1;
	float qC = B1 - A1;

	float a = (pA * A1p + pB * B1p + pC * C1p) / wABC;
	float b = (qA * A1p + qB * B1p + qC * C1p) / wABC;
	float c = (wA * A1p + wB * B1p + wC * C1p) / wABC;

	float d = (pA * A2p + pB * B2p + pC * C2p) / wABC;
	float e = (qA * A2p + qB * B2p + qC * C2p) / wABC;
	float f = (wA * A2p + wB * B2p + wC * C2p) / wABC;
	
	//T(x,y)=(ax+by+c,dx+ey+f)
	printf("2026 new loc: %.0f,%.0f\n", 
			a * special_lights[3][0] + b * special_lights[3][1] + c,
			d * special_lights[3][0] + e * special_lights[3][1] + f);
	return 0;
}
