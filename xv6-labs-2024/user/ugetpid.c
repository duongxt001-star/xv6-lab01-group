#include "kernel/types.h"
#include "kernel/riscv.h"
#include "kernel/memlayout.h"
#include "kernel/usyscall.h"
#include "user/user.h"

int
ugetpid(void)
{
  struct usyscall *u = (struct usyscall *)USYSCALL;
  return u->pid;
}

int
main(void)
{
  int pid_syscall = getpid();
  int pid_fast = ugetpid();

  printf("getpid=%d ugetpid=%d\n", pid_syscall, pid_fast);
  return pid_syscall == pid_fast ? 0 : 1;
}