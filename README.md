# dev-quotes

This program is made for learning purposes on FUSE and specifically with
the submodule CUSE, to write character devices in user space.

The intention is very simple, create a character device on `/dev/quotes`
that, when read, returns a random quote every new line.

## Build

This program depends on having the kernel module **cuse** enabled.
As and admin, you can use this command to enable it.

```sh
modprobe cuse
```

This kernel module enables `/dev/cuse` in your filesystem, and
to interact with it, it uses **fuse3** that you should install.

As I'm working with Fedora, as an admin, you can install it with:

```sh
dnf install fuse3-devel
```

Once all of this is done, the very simple Makefile provided
can build the program with:

```sh
make build
```

Which will output the binary in `./build/dev-quote`.

To rebuild it, must use:

```sh
make rebuild
```

## Usage

CUSE, and I assume that FUSE, works by providing a main function in
it's library, which will deal with every complexity of binary the binary
protocol, parallelism and quirks of talking directly with `/dev/cuse`.

This make the library expose a configuration to be filled, and forwarding
arguments from main to it's own main function `cuse_lowlevel_main`.

What this enables is a series of generic arguments available for anyone
using *cuse*, which are:

```
-f
  Run in foreground, and stop when interrupting with C^c.

-d
  Enable debug mode. Print debug traces from fuse.
```

More flags are available, but I'm not aware of and did not use to
develop this simple tool.
