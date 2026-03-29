#include <stdio.h>


void infinite_rec()
{
  infinite_rec();
}

int main (int argc, char **argv)
{
  printf("Hello?!");
  infinite_rec();
}
