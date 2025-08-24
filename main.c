#include <stdio.h>
#include <stdlib.h>

const char* possible_moves[18] = {"U", "U'", "U2",
                                  "D", "D'", "D2",
                                  "R", "R'", "R2",
                                  "L", "L'", "L2",
                                  "B", "B'", "B2",
                                  "F", "F'", "F2"};
                                  

// A cube will be an array of 6 3x3 char arrays 

char** init_face(char c) {
	char** face = malloc(sizeof(char*) * 3);
	for (int i = 0; i < 3; i++) {
		face[i] = malloc(sizeof(char) * 3);
		for (int j = 0; j < 3; j++) {
			face[i][j] = c;
		}
	}
	return face;
}

char*** init_solved_cube() {
	char colors[6] = {'w', 'o', 'g', 'r', 'b', 'y'};
	char*** cube = malloc(sizeof(char**) * 6);
	
	for(int i = 0; i < 6; i++) {
		cube[i] = init_face(colors[i]);	
	}
	
	return cube;
}

int char_to_col(char c) {
	int escape_c[6] = {0, 91, 32, 31, 34, 33};
	char colors[6] = {'w', 'o', 'g', 'r', 'b', 'y'};
	int i = 0;

	while(colors[i] != c) {
		i++;
	}
	return escape_c[i];
}

void print_row(char** const face, int row) {
	for (int i = 0; i < 3; i++) {
		int color = char_to_col(face[row][i]);
		printf("\033[%im[", color);
		printf("\033[%im]", color);
	}
	printf("\033[0m");
}

// print format: W
//  	       O G R B
//               Y
// With each face being a 3x3 face of squares wchich get outputed as a 1x2 
// square along with a border around each face
void print_cube(char*** cube) {
	printf("        ------ \n");

	// Prints the white face
	char** white_face = cube[0];
	for (int i = 0; i < 3 ; i++) {
		printf("       |");

		print_row(white_face, i);	

		printf("|\n");
	}
	
	printf(" ------ ------ ------ ------\n");

	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 4; j++) {
			printf("|");
			print_row(cube[j + 1], i);
		}
		printf("|\n");
	}
	
	printf(" ------ ------ ------ ------\n");

	char** yellow_face = cube[5];
	for (int i = 0; i < 3 ; i++) {
		printf("       |");

		print_row(yellow_face, i);	

		printf("|\n");
	}
	printf("        ------ ");

}
 // Clockwise
void rotate_face(char** face) {
	char tempc = face[0][0];
	char tempe = face[0][1];
		
	// Rotates edges
	face[0][1] = face[1][0];
	face[1][0] = face[2][1];
	face[2][1] = face[1][2];
	face[1][2] = tempe;

	// Rotates corners
	face[0][0] = face[2][0];
	face[2][0] = face[2][2];
	face[2][2] = face[0][2];
	face[0][2] = tempc;
}

void do_move(char*** cube, char* move) {
	if (move == "U") {
		// Rotates the white face
		char** w_face = cube[0];
		char** o_face = cube[1];
		char** g_face = cube[2];
		char** r_face = cube[3];
		char** b_face = cube[4];

		rotate_face(w_face);

		// Rotates the below edges
		char tempc1 = g_face[0][0];
		char tempc2 = g_face[0][2];
		char tempe2 = g_face[0][1];

		// Rotates corners
		g_face[0][0] = r_face[0][0];
		r_face[0][0] = b_face[0][0];
		b_face[0][0] = o_face[0][0];
		o_face[0][0] = tempc1;

		g_face[0][2] = r_face[0][2];
		r_face[0][2] = b_face[0][2];
		b_face[0][2] = o_face[0][2];
		o_face[0][2] = tempc2;

		g_face[0][1] = r_face[0][1];
		r_face[0][1] = b_face[0][1];
		b_face[0][1] = o_face[0][1];
		o_face[0][1] = tempe2;
	} else if (move == "U'") {
		do_move(cube, "U2");
		do_move(cube, "U");
	} else if (move == "U2") {
		do_move(cube, "U");
		do_move(cube, "U");
	}
}

int main() {
	char*** cube = init_solved_cube();
	

	printf("\033[2J\033[H");
	print_cube(cube);

	while (1) {
		printf("\033[2J\033[H");
		print_cube(cube);
		printf("Spaceing");
		char asd = scanf("%c");
		do_move(cube, "U");
	}

	return 0;
}
