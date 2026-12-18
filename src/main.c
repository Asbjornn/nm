#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <string.h>
#include <elf.h>

// int global_var = 42;
// static int static_var = 10;

int clean_end(int return_status, int fd, void *ptr, size_t size) {
	close(fd);
	if (ptr != NULL)
		munmap(ptr, size);
	return (return_status);
}

int	main(int argc, char **argv) {
	if (argc == 1)
	{
		fprintf(stderr, "use a file as parametrer\n");
		return 1;
	}

	int fd = open(argv[1], O_RDONLY);
	if (fd == -1)
	{
		fprintf(stderr, "Can't open the file '%s'\n", argv[1]);
		return 1;
	}

	struct stat st;
	if (fstat(fd, &st) == -1)
	{
		fprintf(stderr, "Stat function failed\n");
		close (fd);
		return 1;
	}

	if (!S_ISREG(st.st_mode))
		return (clean_end(1, fd, NULL, 0));
	
	if (st.st_size < 16)
		return (clean_end(1, fd, NULL, 0));

	printf("size = %ld\n", st.st_size);
	
	void *ptr = mmap(NULL, st.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
	if (ptr == MAP_FAILED)
	{
		fprintf(stderr, "mmap function failed\n");
		close(fd);
		return 1;
	}

	unsigned char *bytes = ptr;

	// print les magic number du header
	for (int i = 0; i < 16; i++)
		printf("%02x ", bytes[i]);
	printf("\n");

	if (bytes[0] != 0x7f || bytes [1] != 'E' || bytes[2] != 'L' || bytes[3] != 'F')
	{
		fprintf(stderr, "not an ELF file\n");
		return (clean_end(1, fd, ptr, st.st_size));
	}
	printf("It's a ELF file !\n");

	if (bytes[4] != 1 && bytes[4] != 2)
		return (clean_end(1, fd, ptr, st.st_size));
	
	if (bytes[5] != 1)
		return (clean_end(1, fd, ptr, st.st_size));

	// cast le ptr en structure elf pour acceder a tous les champs du headers
	Elf64_Ehdr *header = (Elf64_Ehdr *)ptr;
	printf("e_shoff = %lu\n", (unsigned long)header->e_shoff);
	printf("e_shnum = %u\n", header->e_shnum);

	if (header->e_shentsize != sizeof(Elf64_Shdr))
	{
		fprintf(stderr, "not a 64bit file\n");
		return clean_end(1, fd, ptr, st.st_size);
	}

	long int end_file = header->e_shoff + header->e_shnum * sizeof(Elf64_Shdr);
	printf("end_file = %ld\nsize = %ld\n", end_file, st.st_size);
	if (end_file > st.st_size)
	{
		fprintf(stderr, "fichier corrompu\n");
		return clean_end(1, fd, ptr, st.st_size);
	}

	// cast en shdr pour lire les sections
	Elf64_Shdr *shdr = (Elf64_Shdr *)(bytes + header->e_shoff);

	for (int i = 0; i < header->e_shnum; i++)
	{
		printf("section [%d], type: %u\n", i, shdr[i].sh_type);
		if (shdr[i].sh_type == SHT_SYMTAB)
		{
			printf("section [%d] est le .symtab\n", i);
		}

	}

	return (clean_end(0, fd, ptr, st.st_size));
}