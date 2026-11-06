#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/ptree.h"
#include "user/user.h"

static struct ptreeinfo procs[NPROC];
static int n;

static void
print_tree(int idx, int depth)
{
  for(int i = 0; i < depth; i++)
    printf("  ");
  printf("%d %s state=%d mem=%d\n", procs[idx].pid, procs[idx].name,
         procs[idx].state, (int)procs[idx].memsize);

  for(int i = 0; i < n; i++){
    if(procs[i].ppid == procs[idx].pid)
      print_tree(i, depth + 1);
  }
}

int
main(int argc, char *argv[])
{
  n = ptree(procs, NPROC);
  if(n < 0){
    fprintf(2, "pstree: ptree failed\n");
    exit(1);
  }

  // gốc = tiến trình mà cha không nằm trong danh sách (vd init, ppid = 0)
  for(int i = 0; i < n; i++){
    int has_parent = 0;
    for(int j = 0; j < n; j++){
      if(procs[j].pid == procs[i].ppid){
        has_parent = 1;
        break;
      }
    }
    if(!has_parent)
      print_tree(i, 0);
  }
  exit(0);
}