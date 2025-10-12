#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <time.h>
#include <stdint.h>




int board[9][9];
int valid[27]; /* supports up to 27 threads (mode 2) */




typedef struct {
  int row;
  int column;
} parameters;




/* validates that one row contains the digits 1–9 exactly once */
void* check_row(void* param) {
  parameters* data = (parameters*) param;
  int row = data->row;
  int seen[10] = {0};  /* track which digits have appeared */




  for (int j = 0; j < 9; j++) {
      int num = board[row][j];
      if (num < 1 || num > 9 || seen[num]) {
          pthread_exit((void*)0);  /* invalid if duplicate or out of range */
      }
      seen[num] = 1;
  }
  pthread_exit((void*)1);
}




/* validates that one column contains the digits 1–9 exactly once */
void* check_column(void* param) {
  parameters* data = (parameters*) param;
  int col = data->column;
  int seen[10] = {0};




  for (int i = 0; i < 9; i++) {
      int num = board[i][col];
      if (num < 1 || num > 9 || seen[num]) {
          pthread_exit((void*)0);
      }
      seen[num] = 1;
  }
  pthread_exit((void*)1);
}




/* validates that one 3x3 subgrid contains digits 1–9 exactly once */
void* check_subgrid(void* param) {
  parameters* data = (parameters*) param;
  int startRow = data->row;
  int startCol = data->column;
  int seen[10] = {0};




  for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 3; j++) {
          int num = board[startRow + i][startCol + j];
          if (num < 1 || num > 9 || seen[num]) {
              pthread_exit((void*)0);
          }
          seen[num] = 1;
      }
  }
  pthread_exit((void*)1);
}




/* used in mode 1. checks all rows in a single thread */
void* check_all_rows(void* param) {
  for (int i = 0; i < 9; i++) {
      int seen[10] = {0};
      for (int j = 0; j < 9; j++) {
          int num = board[i][j];
          if (num < 1 || num > 9 || seen[num]) {
              pthread_exit((void*)0);
          }
          seen[num] = 1;
      }
  }
  pthread_exit((void*)1);
}




/* used in mode 1. checks all columns in a single thread */
void* check_all_columns(void* param) {
  for (int j = 0; j < 9; j++) {
      int seen[10] = {0};
      for (int i = 0; i < 9; i++) {
          int num = board[i][j];
          if (num < 1 || num > 9 || seen[num]) {
              pthread_exit((void*)0);
          }
          seen[num] = 1;
      }
  }
  pthread_exit((void*)1);
}




/* reads a Sudoku board from a text file into the global array
and prints the board in 9x9 grid form */
void read_file(const char* filename) {
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
      printf("Error opening file.\n");
      return;
  }




  int count = 0;
  int done = 0;




  /* read up to 81 integers into the board */
  for (int i = 0; i < 9 && !done; i++) {
      for (int j = 0; j < 9; j++) {
          if (fscanf(file, "%d", &board[i][j]) != 1) {
              done = 1;
              break;
          }
          count++;
      }
  }




  /* detect extra numbers beyond 81 */
  int extra;
  int has_extra = (fscanf(file, "%d", &extra) == 1);
  fclose(file);




  /* print board */
  printf("BOARD STATE IN %s:\n", filename);
  for (int i = 0; i < 9; i++) {
      for (int j = 0; j < 9; j++) {
          if (i * 9 + j < count)
              printf("%d ", board[i][j]);
      }
      if (i * 9 < count)
          printf("\n");
  }




  /* exit early if file contents invalid */
  if (count != 81 || has_extra) {
      printf("SOLUTION: NO\n");
      exit(0);
  }
}




/* handles mode 1 and mode 2
mode 1 uses 11 threads (1 for rows, 1 for columns, 9 for subgrids)
mode 2 uses 27 threads (9 rows, 9 columns, 9 subgrids) */
int main(int argc, char* argv[]) {
  if (argc < 3) {
      printf("usage: ./main <mode> <input_file>\n");
      return 1;
  }




  int mode = atoi(argv[1]); /* mode 1 = 11 threads, mode 2 = 27 threads */
  char* filename = argv[2];




  read_file(filename);




  clock_t start = clock(); /* start timer to measure execution time */




  pthread_t threads[27]; /* thread handles for up to 27 threads */
  int thread_index = 0;
  parameters *data;




/* Mode 1: 1 thread checks all rows 1 thread checks all columns
9 threads check each 3x3 subgrid */
  if (mode == 1) {
      data = malloc(sizeof(parameters));
      data->row = 0;
      data->column = 0;
      pthread_create(&threads[thread_index++], NULL, check_all_rows, data);




      data = malloc(sizeof(parameters));
      data->row = 0;
      data->column = 0;
      pthread_create(&threads[thread_index++], NULL, check_all_columns, data);




      for (int i = 0; i < 9; i += 3) {
          for (int j = 0; j < 9; j += 3) {
              data = malloc(sizeof(parameters));
              data->row = i;
              data->column = j;
              pthread_create(&threads[thread_index++], NULL, check_subgrid, data);
          }
      }
  }


/* Mode 2: 9 threads check rows 9 threads check columns
9 threads check subgrids*/
  else if (mode == 2) {
      /* create 9 threads for rows */
      for (int i = 0; i < 9; i++) {
          data = malloc(sizeof(parameters));
          data->row = i;
          data->column = 0;
          pthread_create(&threads[thread_index++], NULL, check_row, data);
      }

      /* create 9 threads for columns */
      for (int j = 0; j < 9; j++) {
          data = malloc(sizeof(parameters));
          data->row = 0;
          data->column = j;
          pthread_create(&threads[thread_index++], NULL, check_column, data);
      }

      /* create 9 threads for 3x3 subgrids */
      for (int i = 0; i < 9; i += 3) {
          for (int j = 0; j < 9; j += 3) {
              data = malloc(sizeof(parameters));
              data->row = i;
              data->column = j;
              pthread_create(&threads[thread_index++], NULL, check_subgrid, data);
          }
      }
  }

  /* handle invalid mode input */
  else {
      printf("Invalid mode. Use 1 or 2.\n");
      return 1;
  }

/* wait for all created threads to finish and store the results */
  for (int i = 0; i < thread_index; i++) {
      void *status;
      pthread_join(threads[i], &status);
      valid[i] = (int)(intptr_t)status;
  }

/* after all threads complete, check whether every thread
returned a valid result (1). If any returned 0, the puzzle is invalid */
  int all_valid = 1;
  for (int i = 0; i < thread_index; i++) {
      if (valid[i] == 0) {
          all_valid = 0;
          break;
      }
  }


  /* stop timer and calculate execution duration */
  clock_t end = clock();
  double seconds = (double)(end - start) / CLOCKS_PER_SEC;


  printf("SOLUTION: %s (%.4f seconds)\n", all_valid ? "YES" : "NO", seconds);


  return 0;
}