#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"

#define PATHSZ 256

static int
nextent(int fd, char *dir, char *full, int onlyDir, char *name, int *isdir)
{
  struct dirent de;
  struct stat st;

  while(read(fd, &de, sizeof(de)) == sizeof(de)){
    if(de.inum == 0)
      continue;
    if(strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0)
      continue;

    memmove(name, de.name, DIRSIZ);
    name[DIRSIZ] = 0;

    if(strlen(dir) + 1 + strlen(name) + 1 > PATHSZ)
      continue;  // duong dan qua dai, bo qua

    strcpy(full, dir);
    int len = strlen(full);
    if(len > 0 && full[len - 1] != '/')
      full[len++] = '/';
    strcpy(full + len, name);

    if(stat(full, &st) < 0)
      continue;

    *isdir = (st.type == T_DIR);
    if(onlyDir && !*isdir)
      continue;
    return 1;
  }
  return 0;
}

static void
tree(char *dir, char *prefix, int level, int maxDepth, int onlyDir)
{
  int fd;
  char *full, *newprefix;
  char cur[DIRSIZ + 1], nxt[DIRSIZ + 1];
  int curdir = 0, nxtdir = 0;
  int has, hasnext;

  if((fd = open(dir, 0)) < 0){
    fprintf(2, "tree: cannot open %s\n", dir);
    return;
  }

  full = malloc(PATHSZ);
  newprefix = malloc(PATHSZ);
  if(full == 0 || newprefix == 0){
    fprintf(2, "tree: out of memory\n");
    if(full) free(full);
    if(newprefix) free(newprefix);
    close(fd);
    return;
  }

  has = nextent(fd, dir, full, onlyDir, cur, &curdir);
  while(has){
    hasnext = nextent(fd, dir, full, onlyDir, nxt, &nxtdir);
    int last = !hasnext;

    printf("%s%s%s\n", prefix, last ? "└── " : "├── ", cur);

    if(curdir && (maxDepth < 0 || level < maxDepth) &&
       strlen(prefix) + 8 < PATHSZ){
      strcpy(newprefix, prefix);
      strcpy(newprefix + strlen(newprefix), last ? "    " : "│   ");

      strcpy(full, dir);
      int len = strlen(full);
      if(len > 0 && full[len - 1] != '/')
        full[len++] = '/';
      strcpy(full + len, cur);

      tree(full, newprefix, level + 1, maxDepth, onlyDir);
    }

    strcpy(cur, nxt);
    curdir = nxtdir;
    has = hasnext;
  }

  free(full);
  free(newprefix);
  close(fd);
}

int
main(int argc, char *argv[])
{
  char *path = ".";
  int maxDepth = -1;
  int onlyDir = 0;
  struct stat st;

  for(int i = 1; i < argc; i++){
    if(strcmp(argv[i], "-d") == 0){
      onlyDir = 1;
    } else if(strcmp(argv[i], "-L") == 0){
      if(i + 1 >= argc){
        fprintf(2, "usage: tree [path] [-L depth] [-d]\n");
        exit(1);
      }
      maxDepth = atoi(argv[++i]);
      if(maxDepth < 1){
        fprintf(2, "tree: invalid depth\n");
        exit(1);
      }
    } else if(argv[i][0] == '-'){
      fprintf(2, "usage: tree [path] [-L depth] [-d]\n");
      exit(1);
    } else {
      path = argv[i];
    }
  }

  if(stat(path, &st) < 0){
    fprintf(2, "tree: cannot stat %s\n", path);
    exit(1);
  }

  printf("%s\n", path);
  if(st.type == T_DIR)
    tree(path, "", 1, maxDepth, onlyDir);

  exit(0);
}