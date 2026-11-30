#include "kernel/types.h"
#include "kernel/sysinfo.h"
#include "user/user.h"

int
main(void)
{
  struct sysinfo info;

  if(sysinfo(&info) < 0){
    printf("sysinfotest: FAILED\n");
    exit(1);
  }

  if(info.freemem == 0 || info.nproc == 0){
    printf("sysinfotest: FAILED\n");
    exit(1);
  }

  printf("sysinfotest: OK\n");
  exit(0);
}
