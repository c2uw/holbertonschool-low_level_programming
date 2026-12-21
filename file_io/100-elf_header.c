#include <stdio.h>
#include <stdlib.h>
#include <elf.h>
#include <fcntl.h>
#include <unistd.h>

#define HDR_SIZE 32

/**
 * error_exit - prints an error message to stderr and exits with 98
 * @msg: the message
 * @name: extra text appended to the message
 */
void error_exit(char *msg, char *name)
{
	dprintf(STDERR_FILENO, "Error: %s%s\n", msg, name);
	exit(98);
}

/**
 * get_val - reads an unsigned integer from a buffer
 * @p: the buffer
 * @size: number of bytes
 * @big: 1 if big endian, 0 if little endian
 *
 * Return: the value
 */
unsigned long get_val(unsigned char *p, int size, int big)
{
	unsigned long v = 0;
	int i;

	for (i = 0; i < size; i++)
	{
		if (big)
			v = (v << 8) | p[i];
		else
			v |= (unsigned long)p[i] << (8 * i);
	}
	return (v);
}

/**
 * print_os_abi - prints the OS/ABI field
 * @os: the OS/ABI byte
 */
void print_os_abi(unsigned char os)
{
	printf("  %-35s", "OS/ABI:");
	switch (os)
	{
	case 0:
		printf("UNIX - System V\n");
		break;
	case 1:
		printf("UNIX - HP-UX\n");
		break;
	case 2:
		printf("UNIX - NetBSD\n");
		break;
	case 3:
		printf("UNIX - GNU\n");
		break;
	case 6:
		printf("UNIX - Solaris\n");
		break;
	case 7:
		printf("UNIX - AIX\n");
		break;
	case 8:
		printf("UNIX - IRIX\n");
		break;
	case 9:
		printf("UNIX - FreeBSD\n");
		break;
	case 10:
		printf("UNIX - Tru64\n");
		break;
	case 11:
		printf("Novell - Modesto\n");
		break;
	case 12:
		printf("UNIX - OpenBSD\n");
		break;
	case 13:
		printf("VMS - OpenVMS\n");
		break;
	case 14:
		printf("HP - Non-Stop Kernel\n");
		break;
	case 15:
		printf("AROS\n");
		break;
	case 16:
		printf("FenixOS\n");
		break;
	case 97:
		printf("ARM\n");
		break;
	case 255:
		printf("Standalone App\n");
		break;
	default:
		printf("<unknown: %x>\n", os);
	}
}

/**
 * print_type - prints the file type field
 * @t: the type value
 */
void print_type(unsigned long t)
{
	printf("  %-35s", "Type:");
	switch (t)
	{
	case 0:
		printf("NONE (None)\n");
		break;
	case 1:
		printf("REL (Relocatable file)\n");
		break;
	case 2:
		printf("EXEC (Executable file)\n");
		break;
	case 3:
		printf("DYN (Shared object file)\n");
		break;
	case 4:
		printf("CORE (Core file)\n");
		break;
	default:
		printf("<unknown>: %lx\n", t);
	}
}

/**
 * print_ident - prints magic, class, data and version
 * @b: the header buffer
 */
void print_ident(unsigned char *b)
{
	int i;

	printf("ELF Header:\n  Magic:   ");
	for (i = 0; i < 16; i++)
		printf("%02x%c", b[i], i == 15 ? '\n' : ' ');
	printf("  %-35s", "Class:");
	if (b[4] == 1)
		printf("ELF32\n");
	else if (b[4] == 2)
		printf("ELF64\n");
	else
		printf("<unknown: %x>\n", b[4]);
	printf("  %-35s", "Data:");
	if (b[5] == 1)
		printf("2's complement, little endian\n");
	else if (b[5] == 2)
		printf("2's complement, big endian\n");
	else
		printf("<unknown: %x>\n", b[5]);
	printf("  %-35s", "Version:");
	printf("%d", b[6]);
	if (b[6] == EV_CURRENT)
		printf(" (current)");
	printf("\n");
}

/**
 * main - displays the ELF header information of a file
 * @argc: argument count
 * @argv: argument vector
 *
 * Return: 0 on success, exits with 98 on error
 */
int main(int argc, char **argv)
{
	unsigned char b[HDR_SIZE];
	int fd, big;
	ssize_t n;

	if (argc != 2)
		error_exit("Usage: elf_header elf_filename", "");
	fd = open(argv[1], O_RDONLY);
	if (fd == -1)
		error_exit("Can't read file ", argv[1]);
	n = read(fd, b, HDR_SIZE);
	if (n < HDR_SIZE)
		error_exit("Not an ELF file: ", argv[1]);
	if (b[0] != 0x7f || b[1] != 'E' || b[2] != 'L' || b[3] != 'F')
		error_exit("Not an ELF file: ", argv[1]);
	big = (b[5] == 2);
	print_ident(b);
	print_os_abi(b[7]);
	printf("  %-35s%d\n", "ABI Version:", b[8]);
	print_type(get_val(b + 16, 2, big));
	printf("  %-35s0x%lx\n", "Entry point address:",
		get_val(b + 24, b[4] == 2 ? 8 : 4, big));
	if (close(fd) == -1)
		error_exit("Can't close fd ", argv[1]);
	return (0);
}
