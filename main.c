#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <time.h>

int board[9][9];

typedef struct {
   int row;
   int column;
} parameters;


/* check all numbers in one row */
void* check_row(void* param) {
   parameters* data = (parameters*) param;
   int row = data->row;
   int seen[10] = {0};  /* index 1–9 used */




   for (int j = 0; j < 9; j++) {
       int num = board[row][j];
       if (num < 1 || num > 9 || seen[num]) {
           printf("Row %d invalid\n", row);
           pthread_exit((void*)0);
       }
       seen[num] = 1;
   }
   printf("Row %d valid\n", row);
   pthread_exit((void*)1);
}




/* check all numbers in one column */
void* check_column(void* param) {
   parameters* data = (parameters*) param;
   int col = data->column;
   int seen[10] = {0};




   for (int i = 0; i < 9; i++) {
       int num = board[i][col];
       if (num < 1 || num > 9 || seen[num]) {
           printf("Column %d invalid\n", col);
           pthread_exit((void*)0);
       }
       seen[num] = 1;
   }
   printf("Column %d valid\n", col);
   pthread_exit((void*)1);
}




/* check one 3x3 subgrid */
void* check_subgrid(void* param) {
   parameters* data = (parameters*) param;
   int startRow = data->row;
   int startCol = data->column;
   int seen[10] = {0};




   for (int i = 0; i < 3; i++) {
       for (int j = 0; j < 3; j++) {
           int num = board[startRow + i][startCol + j];
           if (num < 1 || num > 9 || seen[num]) {
               printf("Subgrid starting at (%d,%d) invalid\n", startRow, startCol);
               pthread_exit((void*)0);
           }
           seen[num] = 1;
       }
   }
   printf("Subgrid starting at (%d,%d) valid\n", startRow, startCol);
   pthread_exit((void*)1);
}




/* read Sudoku board from file */
void read_file(const char* filename) {
   FILE *file = fopen(filename, "r");
   if (file == NULL) {
       printf("Error opening file.\n");
       return;
   }




   int count = 0;
   int done = 0;




   for (int i = 0; i < 9 && !done; i++) {
       for (int j = 0; j < 9; j++) {
           if (fscanf(file, "%d", &board[i][j]) != 1) {
               done = 1;
               break;
           }
           count++;
       }
   }




   int extra;
   int has_extra = (fscanf(file, "%d", &extra) == 1);
   fclose(file);




   /* print board */
   for (int i = 0; i < 9; i++) {
       for (int j = 0; j < 9; j++) {
           if (i * 9 + j < count)
               printf("%d ", board[i][j]);
       }
       if (i * 9 < count)
           printf("\n");
   }




   if (count != 81 || has_extra) {
       printf("SOLUTION: NO\n");
   }
}




int main(int argc, char* argv[]) {
   if (argc < 3) {
       printf("usage: ./main <mode> <input_file>\n");
       return 1;
   }




   int mode = atoi(argv[1]); /* mode 1 = 11 threads, mode 2 = 27 threads */
   char* filename = argv[2];




   printf("BOARD STATE IN: %s\n", filename);
   read_file(filename);
   printf("\nRunning in mode %d\n", mode);




   pthread_t tid;
   parameters data;
   data.row = 0;
   data.column = 0;




   pthread_create(&tid, NULL, check_row, &data);
   pthread_join(tid, NULL);




   return 0;
}



















