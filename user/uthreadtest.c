#include "kernel/types.h"
#include "user/user.h"
#include "user/uthread.h"

static struct mutex lock;
static int counter = 0;
static int started = 0;

static void
worker(void *arg)
{
  int id = thread_self();

  started++;

  for(int i = 0; i < 5; i++){
    mutex_lock(&lock);

    int temp = counter;

    thread_yield();

    counter = temp + 1;

    printf("Thread %d: counter = %d\n", id, counter);

    mutex_unlock(&lock);

    thread_yield();
  }
}

static void
emptyworker(void *arg)
{
  thread_yield();
}

static void
check(int condition, char *name)
{
  if(condition)
    printf("PASS: %s\n", name);
  else {
    printf("FAIL: %s\n", name);
    exit(1);
  }
}

int
main(void)
{
  thread_init();

  check(thread_self() == 0, "Main thread ID");

  int t1 = thread_create(worker, 0);
  int t2 = thread_create(worker, 0);
  int t3 = thread_create(worker, 0);

  check(t1 == 1 && t2 == 2 && t3 == 3,
        "Thread creation");

  check(started == 0, "No execution before yield");

  check(thread_join(0) == -1, "Reject self join");
  check(thread_join(-1) == -1, "Reject invalid ID");
  check(thread_join(8) == -1, "Reject out of range ID");

  check(thread_join(t1) == 0, "Join thread 1");
  check(thread_join(t2) == 0, "Join thread 2");
  check(thread_join(t3) == 0, "Join thread 3");

  check(counter == 15, "Mutex protects shared counter");

  check(thread_join(t1) == -1, "Reject joined thread");

  int ids[7];

  for(int i = 0; i < 7; i++){
    ids[i] = thread_create(emptyworker, 0);

    check(ids[i] == i + 1, "Thread slot available");
  }

  check(thread_create(emptyworker, 0) == -1,
        "Maximum thread limit");

  for(int i = 0; i < 7; i++){
    check(thread_join(ids[i]) == 0, "Join created thread");
  }

  int reused = thread_create(emptyworker, 0);

  check(reused == 1, "Reuse released thread slot");
  check(thread_join(reused) == 0, "Join reused thread");

  thread_yield();

  printf("\nALL THREAD TESTS PASSED\n");

  exit(0);
}