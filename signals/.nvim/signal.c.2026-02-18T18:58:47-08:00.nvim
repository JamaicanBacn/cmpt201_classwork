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
  // printf uses a buffer and cannot be used with singal handlers
}

/*
 *
 * make the sigaction struct that holds the types
 *
 *
 *
 *
 */

int main() {

  struct sigaction sig;
  sig.sa_handler =
      handler;      // set the function handler to the singal handler function
  sig.sa_flags = 0; // we always set the flags to 0 for no flags
  sigemptyset(&sig.sa_mask); // sa_mask ignores certain signals.

  int ret = sigaction(SIGINT, &sig, NULL); // checks if a signal has come in.
  if (ret == -1) {
    perror("Sigaction() failed");
    exit(EXIT_FAILURE);
  }

  while (1) {
    sleep(1);
  }
}
