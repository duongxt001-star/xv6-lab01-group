#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
#include "sysinfo.h"
#include "ptree.h"

uint64
sys_exit(void)
{
  int n;
  argint(0, &n);
  exit(n);
  return 0;  // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return fork();
}

uint64
sys_wait(void)
{
  uint64 p;
  argaddr(0, &p);
  return wait(p);
}

uint64
sys_sbrk(void)
{
  uint64 addr;
  int n;

  argint(0, &n);
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

uint64
sys_sleep(void)
{
  int n;
  uint ticks0;

  argint(0, &n);
  if(n < 0)
    n = 0;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(killed(myproc())){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  argint(0, &pid);
  return kill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}
uint64
sys_trace(void)
{
  int mask;
  argint(0, &mask);
  myproc()->tracemask = mask;
  return 0;
}
uint64
sys_sysinfo(void)
{
  uint64 addr;
  struct sysinfo info;
  struct proc *p = myproc();

  argaddr(0, &addr);

  info.freemem = freemem();
  info.nproc = nproc();

  if(copyout(p->pagetable, addr, (char *)&info, sizeof(info)) < 0)
    return -1;

  return 0;
}
uint64
sys_ptree(void)
{
  uint64 buf;
  int max;

  argaddr(0, &buf);
  argint(1, &max);

  if(max <= 0 || buf == 0)
    return -1;

  return proc_ptree(buf, max);
}

uint64
sys_pgaccess(void)
{
  uint64 base, ubuf;
  int n;

  argaddr(0, &base);   // địa chỉ ảo của trang đầu tiên
  argint(1, &n);       // số trang cần kiểm tra
  argaddr(2, &ubuf);   // buffer user nhận bitmask

  if(n <= 0 || n > 64) // mask là uint64 nên tối đa 64 trang
    return -1;

  struct proc *p = myproc();
  uint64 mask = 0;
  uint64 start = PGROUNDDOWN(base);

  for(int i = 0; i < n; i++){
    uint64 va = start + (uint64)i * PGSIZE;
    if(va >= MAXVA)    // walk() sẽ panic nếu va >= MAXVA
      return -1;

    pte_t *pte = walk(p->pagetable, va, 0);
    if(pte == 0 || (*pte & PTE_V) == 0)
      continue;        // trang chưa được map

    if(*pte & PTE_A){
      mask |= 1UL << i;   // trang đầu tiên ứng với bit LSB
      *pte &= ~PTE_A;     // xoá để lần gọi sau đo lại
    }
  }

  // chỉ copy đúng số byte cần, vì buffer test chỉ là uint (4 byte)
  if(copyout(p->pagetable, ubuf, (char *)&mask, (n + 7) / 8) < 0)
    return -1;

  return 0;
}