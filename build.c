
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>

#define PREFIX "/usr"
#define BIN_NAME "tex"

struct Arg {
  int argc;
  char **argv;
};

typedef int (*target)(struct Arg *);

struct Target {
  const char *name;
  target func;
};

static int run(const char *command) {
  printf("  %s\n", command);

#ifdef DRY
  return 0;
#else
  int status = system(command);

  if (status == -1) {
    perror("system");
    return 1;
  }

  if (WIFEXITED(status))
    return WEXITSTATUS(status);

  if (WIFSIGNALED(status)) {
    fprintf(stderr, "Command terminated by signal %d\n",
            WTERMSIG(status));
    return 128 + WTERMSIG(status);
  }

  return 1;
#endif
}

static int clean(struct Arg *arg) {
  (void)arg;

  return run("/usr/bin/rm -f " BIN_NAME);
}

static int tex(struct Arg *arg) {
  (void)arg;

  const char *command =
    "/usr/bin/gcc "
    "-o " BIN_NAME " tex.c "
    "-Wall -Wextra -Wpedantic "
    "-std=c23 "
    "$(/usr/bin/pkg-config --cflags --libs sdl2 SDL2_ttf fontconfig lua)";

  return run(command);
}

static int install(struct Arg *arg) {
  (void)arg;

  int ret = tex(arg);

  if (ret != 0)
    return ret;

  return run(
    "/usr/bin/install -D -m 755 "
    BIN_NAME " " PREFIX "/bin/" BIN_NAME
  );
}

static int uninstall(struct Arg *arg) {
  (void)arg;

  return run(
    "/usr/bin/rm -f " PREFIX "/bin/" BIN_NAME
  );
}

static int help(struct Arg *arg) {
  (void)arg;

  puts("Usage: build [target ...]");
  puts("");
  puts("Targets:");
  puts("  tex        Build the editor (default)");
  puts("  clean      Remove the local executable");
  puts("  install    Build and install the editor");
  puts("  uninstall  Remove the installed editor");
  puts("  help       Show this message");

  return 0;
}

static const struct Target targets[] = {
  { "tex",      tex },
  { "clean",    clean },
  { "install",  install },
  { "uninstall", uninstall },
  { "help",     help }
};

static int parse_args(struct Arg *arg) {
  const size_t target_count =
    sizeof(targets) / sizeof(targets[0]);

  if (arg->argc == 1)
    return tex(arg);

  /* Validate all targets before executing anything. */
  for (int i = 1; i < arg->argc; i++) {
    int found = 0;

    for (size_t j = 0; j < target_count; j++) {
      if (strcmp(arg->argv[i], targets[j].name) == 0) {
        found = 1;
        break;
      }
    }

    if (!found) {
      fprintf(stderr, "No rule for target: %s\n",
              arg->argv[i]);
      return 1;
    }
  }

  for (int i = 1; i < arg->argc; i++) {
    for (size_t j = 0; j < target_count; j++) {
      if (strcmp(arg->argv[i], targets[j].name) == 0) {
        int ret = targets[j].func(arg);

        if (ret != 0)
          return ret;

        break;
      }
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

