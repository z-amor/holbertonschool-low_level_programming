#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#define BUF_SIZE 1024
/**
 * close_fd - closes a file descriptor and exits with 100 on error
 * @fd: file descriptor to close
 */
static void close_fd(int fd)
{
if (close(fd) == -1)
{
dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd);
exit(100);
}
}
/**
 * write_all - writes nbytes from buf to fd, handling partial writes
 * @fd: destination file descriptor
 * @buf: source buffer
 * @nbytes: number of bytes to write
 * @dest_name: destination filename for error reporting
 */
static void write_all(int fd, const char *buf, ssize_t nbytes,
const char *dest_name)
{
ssize_t total = 0;
ssize_t w;
while (total < nbytes)
{
w = write(fd, buf + total, nbytes - total);
if (w == -1)
{
dprintf(STDERR_FILENO, "Error: Can't write to %s\n", dest_name);
exit(99);
}
total += w;
}
}
/**
 * main - copies the content of a file to another file
 * @ac: argument count
 * @av: argument vector
 *
 * Return: 0 on success
 */
int main(int ac, char **av)
{
int fd_from, fd_to;
ssize_t r;
char buf[BUF_SIZE];
if (ac != 3)
{
dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
exit(97);
}
fd_from = open(av[1], O_RDONLY);
if (fd_from == -1)
{
dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", av[1]);
exit(98);
}
fd_to = open(av[2], O_CREAT | O_WRONLY | O_TRUNC, 0664);
if (fd_to == -1)
{
dprintf(STDERR_FILENO, "Error: Can't write to %s\n", av[2]);
close(fd_from);
exit(99);
}
r = read(fd_from, buf, BUF_SIZE);
while (r > 0)
{
write_all(fd_to, buf, r, av[2]);
r = read(fd_from, buf, BUF_SIZE);
}
if (r == -1)
{
dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", av[1]);
close(fd_from);
close(fd_to);
exit(98);
}
close_fd(fd_from);
close_fd(fd_to);
return (0);
}
