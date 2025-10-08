#include <stdio.h>
#include <pthread.h>

int board[9][9];

void read_file() {
   FILE *file = fopen("input.txt", "r");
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

int main() {


   printf("BOARD STATE IN: input.txt\n");
   read_file();
   return 0;
}