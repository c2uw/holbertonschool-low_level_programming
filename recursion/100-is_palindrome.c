#include "main.h"

/**
 * str_len - returns the length of a string
 * @s: the string
 *
 * Return: the length of the string
 */
static int str_len(char *s)
{
	if (*s == '\0')
		return (0);
	return (1 + str_len(s + 1));
}

/**
 * check - compares characters from both ends of a string
 * @s: the string
 * @start: index moving forward
 * @end: index moving backward
 *
 * Return: 1 if it is a palindrome, 0 if not
 */
static int check(char *s, int start, int end)
{
	if (start >= end)
		return (1);
	if (s[start] != s[end])
		return (0);
	return (check(s, start + 1, end - 1));
}

/**
 * is_palindrome - checks if a string is a palindrome
 * @s: the string
 *
 * Return: 1 if it is a palindrome, 0 if not
 */
int is_palindrome(char *s)
{
	return (check(s, 0, str_len(s) - 1));
}
