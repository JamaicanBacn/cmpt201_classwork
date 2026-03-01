#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <wait.h>

/*
 * Critical information
 *  fork();
 *  wait();
 *  waitpid();
 *
 *  check the man page.
 *
 */

int main() {
  pid_t pid = fork(); // 1 for parent 0 for child , -1 for fail

  if (pid) // checkinf if it is the parent process
  {

    // if the current process is the parent process
    int wstatus = 0;

    if (waitpid(pid, &wstatus, 0) == -1) {

      perror("waitpid"); // waitpid failed
      exit(EXIT_FAILURE);
    }

    if (WIFEXITED(wstatus)) {
      printf("child done with exit status: %d", wstatus);
    } else {
      printf("child did not exit normally");
    }
  } else {
    // if the current process is the child process
    //
    // volatile just makes it so the line runs
    // this will defreference a nullptr and crash the child
    // notice the return value in the parent process

    *(volatile int *)NULL;
    if (execl("/usr/bin/ls", "-a", "-l", NULL) == -1) {
      perror("execl");
      exit(EXIT_FAILURE);
    }
  }

  return 1;
}
