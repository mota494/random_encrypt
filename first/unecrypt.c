#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>

char	*strcjoin(char *str1, char car)
{
	if (!str1)
		return (NULL);

	char	*newstr = calloc(strlen(str1) + 2, sizeof(char));
	int	i = 0;

	while (str1[i])
	{
		newstr[i] = str1[i];
		i++;
	}
	free(str1);
	newstr[i] = car;
	newstr[i + 1] = '\0';
	return (newstr);
}

char	*catch_key(int fd)
{
	char	*toret;
	char	buf[1];
	int		bytes_read;

	toret = calloc(1, 1);
	while (1)
	{
		bytes_read = read(fd, buf, 1);
		if (bytes_read <= 0)
			break ;
		if (buf[0] == '}')
			break ;
		else if (buf[0] == '{')
			read(fd, buf, 1);
		toret = strcjoin(toret, buf[0]);
	}
	return (toret);
}

void	unecrypt(int key, char *buffer)
{
	if (key > 0)
		printf("%c", buffer[0] - key);
	else
	{
		key *= -1;
		printf("%c", buffer[0] + key);
	}
}

int main(int ac, char **av)
{
	if (ac != 3)
	{
		fprintf(stderr, "Usage: ./unecrypt in_file key_file");
		return (1);
	}

	int in_file = open(av[1], O_RDONLY);
	int key_file = open(av[2], O_RDONLY);
	int key;
	char buffer[1];
	char *get_key;

	while (read(in_file, buffer, 1))
	{
		get_key = catch_key(key_file);
		key = atoi(get_key);
		unecrypt(key, buffer);
		free(get_key);
	}
	close(in_file);
	close(key_file);
	return (0);
}
