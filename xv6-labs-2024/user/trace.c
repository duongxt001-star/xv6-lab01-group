#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

static int
parse_mask(const char *s, int *mask)
{
  int value = 0;

  if(*s == '\0')
    return -1;

  for(; *s; s++) {
    if(*s < '0' || *s > '9')
      return -1;

    int digit = *s - '0';
    if(value > (2147483647 - digit) / 10)
      return -2;
    value = value * 10 + digit;
  }

  *mask = value;
  return 0;
}

int
main(int argc, char *argv[])
{
  int mask;

  if(argc < 3) {
    fprintf(2, "Usage: trace mask command [args...]\n");
    exit(1);
  }

  int mask_status = parse_mask(argv[1], &mask);
  if(mask_status == -1) {
    fprintf(2, "trace: invalid mask '%s'\n", argv[1]);
    fprintf(2, "Usage: trace mask command [args...]\n");
    exit(1);
  }
  if(mask_status == -2) {
    fprintf(2, "trace: mask '%s' exceeds maximum value 2147483647\n", argv[1]);
    fprintf(2, "Usage: trace mask command [args...]\n");
    exit(1);
  }

  trace(mask);
  exec(argv[2], &argv[2]);

  fprintf(2, "trace: exec %s failed\n", argv[2]);
  exit(1);
}