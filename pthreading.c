#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

void *func(void *arg) {
  printf("sleeping in thread\n");
  sleep(3);

  char *msg = (char *)arg;
  printf("%s", msg);

  return NULL;
}

int main() {

  pthread_t thread_id;

  // this is going to make a thread
  // thread id is in thread_id
  // function to exec is fptr
  int status = pthread_create(&thread_id, NULL, func, "Hello threads");

  // wait for the thread to finish
  pthread_join(thread_id, NULL);

  printf("thread done and returned");
}
