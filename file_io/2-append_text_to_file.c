#include <fcntl.h>
#include <unistd.h>
#include "main.h"
/**
 * str_length - computes the length of a string
 * @s: input string
 *
 * Return: number of characters in s
 */
static size_t str_length(char *s)
{
size_t len = 0;
if (s == NULL)
return (0);
while (s[len] != '\0')
len++;
return (len);
}
/**
 * append_text_to_file - appends text at the end of a file
 * @filename: name of the file
 * @text_content: NULL-terminated string to append
 *
 * Return: 1 on success, -1 on failure
 */
int append_text_to_file(const char *filename, char *text_content)
{
int fd;
size_t len;
ssize_t written;
if (filename == NULL)
return (-1);
fd = open(filename, O_WRONLY | O_APPEND);
if (fd == -1)
return (-1);
if (text_content == NULL)
{
close(fd);
return (1);
}
len = str_length(text_content);
written = write(fd, text_content, len);
close(fd);
if (written == -1 || (size_t)written != len)
return (-1);
return (1);
}
