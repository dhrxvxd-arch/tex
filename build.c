#include <stdlib.h>
#include <stdio.h>
#include <string.h>

struct Arg {
  int argc;
  char **argv;
};

typedef int (*target)(struct Arg *);

struct Target {
  const char *name;
  target func;
};

int clean(struct Arg *arg) {
  (void)arg;

  const char *command = "/usr/bin/rm -f tex";
  int ret = 0;

#ifndef DRY
  ret = system(command);
#else
  printf("%s\n", command);
#endif

  return ret;
}

int tex(struct Arg *arg) {
  (void)arg;

  const char *command =
    "/usr/bin/gcc -o tex tex.c "
    "-Wall -Wpedantic -Wextra -std=c23 "
    "$(pkg-config --cflags --libs sdl2 SDL2_ttf)";

  int ret = 0;

#ifndef DRY
  ret = system(command);
#else
  printf("%s\n", command);
#endif

  return ret;
}

int install(struct Arg *arg) {
  (void)arg;

  const char *command =
    "/usr/bin/cp -f tex /usr/bin/tex && "
    "/usr/bin/chmod 755 /usr/bin/tex";

  int ret = 0;

#ifndef DRY
  ret = system(command);
#else
  printf("%s\n", command);
#endif

  return ret;
}

int uninstall(struct Arg *arg) {
  (void)arg;

  const char *command = "/usr/bin/rm -f /usr/bin/tex";
  int ret = 0;

#ifndef DRY
  ret = system(command);
#else
  printf("%s\n", command);
#endif

  return ret;
}

struct Target targets[] = {
  { "tex", tex },
  { "clean", clean },
  { "install", install },
  { "uninstall", uninstall }
};

int parse_args(struct Arg *arg) {
  const int target_count =
    sizeof(targets) / sizeof(targets[0]);

  if (arg->argc == 1)
    return targets[0].func(arg);

  for (int i = 1; i < arg->argc; i++) {
    const char *cur_target = arg->argv[i];
    int found = 0;

    for (int j = 0; j < target_count; j++) {
      if (strcmp(cur_target, targets[j].name) == 0) {
        found = 1;

        int ret = targets[j].func(arg);

        if (ret != 0)
          return ret;

        break;
      }
    }

    if (!found) {
      fprintf(stderr,
              "No rule for target: %s\n",
              cur_target);

      return 1;
    }
  }

  return 0;
}

int main(int argc, char **argv) {
  struct Arg arg = {
    .argc = argc,
    .argv = argv
  };

  return parse_args(&arg);
}
