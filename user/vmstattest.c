#include "kernel/types.h"
#include "kernel/vmstat.h"
#include "user/user.h"

void
showstats(char *label)
{
  struct vmstat st;

  if(vmstat(&st) < 0){
    printf("vmstat failed\n");
    exit(1);
  }

  printf("\n%s\n", label);
  printf("sz: %lu\n", st.sz);
  printf("resident: %lu\n", st.resident);
  printf("lazy: %lu\n", st.lazy);
  printf("ptpages: %lu\n", st.ptpages);
  printf("freepages: %lu\n", st.freepages);

  if(st.resident + st.lazy == (st.sz + 4095) / 4096)
    printf("Page count: PASS\n");
  else
    printf("Page count: FAIL\n");
}

int
main(void)
{
  showstats("Before lazy allocation");

  char *p = sbrklazy(3 * 4096);

  if(p == (char *)-1){
    printf("Allocation failed\n");
    exit(1);
  }

  showstats("After lazy allocation");

  p[0] = 1;

  showstats("After touching one page");

  exit(0);
}