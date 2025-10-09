#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <time.h>

int board[9][9];

typedef struct  {
   int row;
   int column;
} parameters;

//check all numbers in one row
void* check_row(void* param) {
   parameters* data = (parameters*) param;
   int row = data->row;
//Need logic to check if the row has digits 1-9
   printf("Thread checking row %d\n",row);
   pthread_exit(NULL);
}

//check numbers in one column

void* check_column(void* param){
   parameters* data = (parameters*) param;
   int col = data->column;
   //put logic to check columns
   printf("Thread checking row %d\n",col);
   pthread_exit(NULL);
}

//Check one 3x3 subgrid 
void* check_subgrid(void* param){
   parameters* data = (parameters*) param;
   int startRow = data->row;
   int startCol = data->column;
   //put logic to check if the 3x3 grid has digits 1-9 once
   printf("Thread checking subgrid starting at (%d, %d)\n",startRow, startCol);
   pthread_exit(NULL);
}

void read_file(const char* filename) {
   FILE *file = fopen(filename, "r");
   if (file == NULL) {
       printf("Error opening file.\n");
       return;
   }

   int count = 0;  /* count how many numbers we read */
   int done = 0;   /* flag to break out of nested loop */
  
   /* attempt to read 81 numbers  */
   for(int i = 0; i < 9 && !done; i++) {
       for(int j = 0; j < 9; j++) {
           if(fscanf(file, "%d", &board[i][j]) != 1) {
               done = 1;
               break;
           }
           count++;
       }
   }
  
   /* check if there are extra numbers */
   int extra;
   int has_extra = (fscanf(file, "%d", &extra) == 1);
  
   fclose(file);

   /* print what we read */
   for(int i = 0; i < 9; i++) {
       for(int j = 0; j < 9; j++) {
           if(i * 9 + j < count) {  /* only print if we read this number */
               printf("%d ", board[i][j]);
           }
       }
       if(i * 9 < count) {  /* only print newline if this row has data */
           printf("\n");
       }
   }

   /* check if board doesn't have 81 characters it is invalid */
   if(count != 81 || has_extra) {
       printf("SOLUTION: NO\n");
   }
}

int main(int argc,char* argv[]) {
   if(argc < 2){
      printf("usage: ./main <mode> <input_file\n");
      return 1;
   }
   int mode = atoi(argv[1]); //mode 1 = 11 threads mode 2 = 27 threads
   char* filename = argv[2];
   printf("BOARD STATE IN: input.txt\n");
   read_file(filename);
   printf("\nRunning in mode %d\n",mode);

   pthread_t tid;
   parameters data;
   data.row = 0;
   data.column = 0;
   pthread_create(&tid,NULL,check_row,&data);
   pthread_join(tid,NULL);
   
   return 0;
}
