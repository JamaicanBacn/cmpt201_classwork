#define _POSIX_C_SOURCE 200809

#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <wait.h>

void handler(int signum) {
  char *msg = "signal was caught: CTRL-C\n";
  write(STDOUT_FILENO, msg, strlen(msg));
}

int main() {

  pid_t pid = fork();

  if (pid) {
    // set the sig struct
    struct sigaction sig;
    sig.sa_handler = handler;
    sig.sa_flags = 0;
    sigemptyset(&sig.sa_mask);

    int ret = sigaction(SIGINT, &sig, NULL);

    if (ret == -1) {
      perror("sigaction failed");
      exit(EXIT_FAILURE);
    }

    printf("sleeping for child function... \n");
    while (1) {
      sleep(1);
    }
  } else {

    while (true) {
      sleep(3);
      printf("hey parent\n");
      if (kill(getppid(), SIGINT) == -1) {

        perror("Unable to send signal to parent.");
        exit(EXIT_FAILURE);
      }
    }
  }

  return 1;
}
