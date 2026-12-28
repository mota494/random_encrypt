#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*join;
	size_t	len_s1;
	size_t	len_s2;
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	len_s1 = 0;
	len_s2 = 0;
	while (s1[len_s1])
		len_s1++;
	while (s2[len_s2])
		len_s2++;
	join = malloc(sizeof(char) * (len_s1 + len_s2 + 1));
	if (!join)
		return (NULL);
	while (j < len_s1)
		join[i++] = s1[j++];
	j = 0;
	while (j < len_s2)
		join[i++] = s2[j++];
	join[i] = '\0';
	return (join);
}

void	random_numbers(char *line, FILE *output, FILE *key)
{
	srand(time(NULL));
	int	i = 0, num = 0;
	 while (line[i])
	 {
		 num = rand() % 80 + 1;
		 if (line[i] + num > 126)
		 {
			 fprintf(output, "%c", line[i] - num);
			 fprintf(key, "{-%d}", num);
		 }
		 else
		 {
			fprintf(output, "%c", line[i] + num);
			fprintf(key, "{%d}", num);
		 }
		 i++;
	 }
}

int main(int ac, char **av)
{
	char	buffer[2000];

	if (ac != 2)
	{
		fprintf(stderr, "./encrypt textfile.txt");
		return (1);
	}
	FILE *fp = fopen(av[1], "r");
	if (!fp)
	{
		fprintf(stderr, "file error");
		return (1);
	}

	//files
	
	srand(time(NULL));

	//generate file name
	char	file_name[5];
	int		i = 0;
	int		num = 0;
	while (i < 5)
	{
		num = rand() % 80 + 1;
		printf("[%d]", num);
		file_name[i] = 33 + num;
		i++;
	}
	file_name[4] = '\0';
	char	*out_file = ft_strjoin(file_name, "_output.txt");
	char	*key_file = ft_strjoin(file_name, "_key.txt");

	FILE *output = fopen(out_file, "a");
	FILE *key = fopen(key_file, "a");
	while (fgets(buffer, sizeof(buffer), fp))
		random_numbers(buffer, output, key);
	free(out_file);
	free(key_file);
	fclose(output);
	fclose(key);
	fclose(fp);
	return (0);
}
