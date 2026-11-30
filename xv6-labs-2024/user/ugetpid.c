#include "kernel/types.h"
#include "kernel/riscv.h"
#include "kernel/memlayout.h"
#include "kernel/usyscall.h"
#include "user/user.h"



int
main(void)
{
  int pid_syscall = getpid();
  int pid_fast = ugetpid();

  printf("getpid=%d ugetpid=%d\n", pid_syscall, pid_fast);
  exit(pid_syscall == pid_fast ? 0 : 1);
}