#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "user/user.h"

long du(char *path, int all, int summary, int root) {
  int fd;
  struct stat st;
  long total = 0;

  fd = open(path, O_RDONLY);
  if (fd < 0) {
    fprintf(2, "du: cannot open %s\n", path);
    return 0;
  }

  if (fstat(fd, &st) < 0) {
    fprintf(2, "du: cannot stat %s\n", path);
    close(fd);
    return 0;
  }

  if (st.type == T_FILE || st.type == T_DEVICE) {
    total = st.size;
    close(fd);

    if (all && !summary) {
      printf("%d\t%s\n", (int)total, path);
    }

    return total;
  }

  if (st.type != T_DIR) {
    close(fd);
    return 0;
  }

  struct dirent de;
  char name[DIRSIZ + 1];
  char buf[512];
  int pathlen;
  int namelen;

  pathlen = strlen(path);

  while (read(fd, &de, sizeof(de)) == sizeof(de)) {
    if (de.inum == 0) {
      continue;
    }

    memmove(name, de.name, DIRSIZ);
    name[DIRSIZ] = '\0';

    if (strcmp(name, ".") == 0 ||
        strcmp(name, "..") == 0) {
      continue;
    }

    namelen = strlen(name);

    if (pathlen + namelen + 2 > sizeof(buf)) {
      fprintf(2, "du: path too long\n");
      continue;
    }

    memmove(buf, path, pathlen);

    if (pathlen > 0 && path[pathlen - 1] == '/') {
      memmove(buf + pathlen, name, namelen + 1);
    } else {
      buf[pathlen] = '/';
      memmove(buf + pathlen + 1, name, namelen + 1);
    }

    total += du(buf, all, summary, 0);
  }

  close(fd);

  if (!summary) {
    printf("%d\t%s\n", (int)total, path);
  }

  return total;
}

int main(int argc, char *argv[]) {
  char *path = ".";
  int all = 0;
  int summary = 0;
  int path_set = 0;
  int i;
  long total;

  for (i = 1; i < argc; i++) {
    if (strcmp(argv[i], "-a") == 0) {
      all = 1;
    } else if (strcmp(argv[i], "-s") == 0) {
      summary = 1;
    } else if (path_set == 0) {
      path = argv[i];
      path_set = 1;
    } else {
      fprintf(2, "Usage: du [path] [-a] [-s]\n");
      exit(1);
    }
  }

  total = du(path, all, summary, 1);

  if (summary) {
    printf("%d\t%s\n", (int)total, path);
  }

  exit(0);
}