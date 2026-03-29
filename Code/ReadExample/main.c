#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>

int main (int argc, char** argv)
{
  int fd = open("data.txt", O_APPEND|O_CREAT,0644);
 
  printf ("fd=%d\n", fd); 
  
  char* buffer;
  size_t len = 4;
  ssize_t read_data = read (fd, buffer, len);

  printf ("read data=%ld\n", read_data);
  printf("%s\n", buffer);
  int std_fd = 0;
  ssize_t write_len = write (std_fd, "\nHello\n", 7);

  printf("Write Length=%ld\n", write_len);
 

} 
