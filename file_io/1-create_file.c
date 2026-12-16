#include "main.h"

/**
 * _strlen - returns the length of a string
 * @s: input string
 *
 * Return: length of string
 */
static size_t _strlen(const char *s)
{
	size_t len = 0;

	if (!s)
		return (0);

	while (s[len])
		len++;

	return (len);
}

/**
 * create_file - creates a file and writes text_content to it
 * @filename: name of the file to create
 * @text_content: NULL-terminated string to write to the file
 *
 * Return: 1 on success, -1 on failure
 */
int create_file(const char *filename, char *text_content)
{
	int fd;
	size_t len;
	ssize_t n_written;

	if (!filename)
		return (-1);

	fd = open(filename, O_CREAT | O_RDWR | O_TRUNC, 0600);
	if (fd == -1)
		return (-1);

	if (text_content)
	{
		len = _strlen(text_content);
		if (len > 0)
		{
			n_written = write(fd, text_content, len);
			if (n_written == -1 || (size_t)n_written != len)
			{
				close(fd);
				return (-1);
			}
		}
	}

	close(fd);
	return (1);
}
