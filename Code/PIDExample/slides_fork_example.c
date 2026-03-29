#include <sys/types.h>
#include <stdio.h>
#include <unistd.h>

int main ()
{
  pid_t pid;
  printf ("About to fork a new process...");
  pid = fork ();
  if (pid < 0)
  {
    fprintf(stderr, "Fork failed\n");
    return 1;
  }
  else if (pid == 0)
  {
    execlp("/bin/ls", "ln", NULL);
  }
  else
  {
    wait (NULL);
    printf("Child Complete\n");
  }
  return 0;
}

