#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

struct student_info_t
{
  int id;         // 4 bytes
  char name[128]; // 128 bytes
  double GPA;     // 8
};

int factorial (int x)
{
  
  struct student_info_t  *data = (struct student_info_t*) malloc (sizeof(struct student_info_t));
  
  if (x==0)
    return 1;
  else
    return x*factorial(x-1);
}

int main (int argc, char **argv)
{

  struct student_info_t  *data = (struct student_info_t*) malloc (sizeof(struct student_info_t));

  //struct student_info_t *moredata = data;

  int result = factorial (15);

  printf("sizeof(int)=%ld\n", sizeof(int));
  printf("sizeof(double)=%ld\n", sizeof(double));
  printf("sizeof(char)=%ld\n", sizeof(char));

  printf("sizeof(student_info_t)=%ld\n", sizeof(struct student_info_t));

  
  printf("15! = %d\n", result);
  printf("Goodbye!\n");
  free (data);
}


