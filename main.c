// The main purpose of this program is to learn about
// FUSE and it's submodule CUSE to create a *character device*
// in /dev/quotes that when read it, will print a random quote
// line by line.
//
// A good example to follow, in which this program is
// partially based, is this:
// https://libfuse.github.io/doxygen/cuse_8c.html

#define FUSE_USE_VERSION 35

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fuse3/cuse_lowlevel.h>

// Data to work with
const char* quotes[] = {
  "Buenos días, Andalucía - Califato 3/4\n",
  "¿Que me estás contando, bacalao? - Yo mismo\n",
  "Jajaja ¡Lo ha dicho! - Un tío feliz\n",
  "Alcachofas con lacón - Un tío triste\n",
};

const size_t NUM_QUOTES = (sizeof(quotes) / sizeof(quotes[0]));

void open_h(fuse_req_t req, struct fuse_file_info *info) {
  // This basically allows me te directly write.
  // Otherwise, the kernel may buffer and apply
  // stuff over my IO. I don't know exactly which
  // stuff, but well... Just experimenting.
  info->direct_io = 1;
  fuse_reply_open(req, info);
}

void read_h(fuse_req_t req, size_t size, off_t offset, struct fuse_file_info *info) {
  const char *quote = quotes[rand() % NUM_QUOTES];
  size_t len = strlen(quote);

  if (len > size) {
    len = size;
  }

  fuse_reply_buf(req, quote, len);
}

int main(int argc, char* argv[]) {
  printf("Initializing CUSE fs!\n");

  const char* ci_argv[] = {
    "DEVNAME=quotes"
  };

  struct cuse_info ci = {
    .dev_major = 0,
    .dev_minor = 0,
    .dev_info_argc = 1,
    .dev_info_argv = ci_argv,
    // It seems that I do not need this flag.
    // The device file I'm making is too much simple
    // to need this functionality, although I do not
    // fully understand why.
    // .flags = CUSE_UNRESTRICTED_IOCTL,
    .flags = 0,
  };

  struct cuse_lowlevel_ops cops = {
    .open = open_h,
    .read = read_h,
  };

  // We forward all CLI arguments to fuse/cuse.
  // The more important one is -f to make the program run in foreground
  // to be able to close it while testing it.
  // Then there's also -d to enable debug output, just to learn
  // more about /dev/cuse and it's behaviour.
  int exit = cuse_lowlevel_main(argc, argv, &ci, &cops, NULL);

  return exit;
}
