#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <time.h>
#include <stdint.h>

int board[9][9];
int valid[11]; //1 for each thread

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
   pthread_exit((void*)1);
}

//check all rows
void* check_all_rows(void* param){
   for(int i = 0; i < 9; i++){
      int seen[10] = {0};
      for(int j = 0; j < 9; j++){
        int num = board[i][j];
         if(num <1 || num > 9 || seen[num]){
            pthread_exit((void*)0);
         }
         seen[num] = 1;
      }
   }
   pthread_exit((void*)1);
}

//check all columns
void* check_all_columns(void* param){
   for (int j = 0; j < 9; j++){
      int seen[10] = {0};
      for (int i = 0; i < 9; i++){
         int num = board[i][j];
         if (num < 1 || num > 9 || seen[num]){
            pthread_exit((void*)0);
         }
         seen[num] = 1;
      }
   }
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
   clock_t start = clock();
   
   pthread_t threads[11];
   int thread_index =0;

   //1 thread for all rows
   parameters *data; 
   data = malloc(sizeof(parameters));
   data ->row = 0;
   data->column = 0;
   pthread_create(&threads[thread_index++],NULL,check_all_rows,data);

   //1 thread for all columns
   data = malloc(sizeof(parameters));
   data->row = 0;
   data->column = 0;
   pthread_create(&threads[thread_index++],NULL, check_all_columns,data);

   //9 threads for each subgrid
   for(int i = 0; i < 9; i +=3){
      for(int j = 0; j < 9; j +=3){
         data = malloc(sizeof(parameters));
         data->row = i;
         data->column = j;
         pthread_create(&threads[thread_index++],NULL,check_subgrid,data);
      }
   }
   //wait for threads
   for( int i = 0; i < 11; i++){
      void *status;
      pthread_join(threads[i],&status);
      valid[i] = (int)(intptr_t)status;
   }

   //check results
   int all_valid = 1;
   for(int i = 0; i < 11; i++){
      if(valid[i]==0){
         all_valid = 0;
         break;
      }
   }
   clock_t end = clock();
   double seconds = (double)(end - start) / CLOCKS_PER_SEC;
   printf("SOLUTION: %s (%.4f seconds)\n",all_valid ? "YES" : "NO", seconds);
   return 0;
}



















