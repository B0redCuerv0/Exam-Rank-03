#include "gnl.h"
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
char *ft_strchr(char *s, int c)
{
  int i = 0;
  while(s[i])
  {
	  if (s[i] == c)
		return s + i;
	  i++;
  }
  if (c == '\0')
	return s + i; 
  else
	return NULL;
}

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	size_t				i = 0;
	unsigned char		*d = (unsigned char *)dest; 
	unsigned char		*s = (unsigned char *)src;

	if (!dest && !src)
		return NULL;
	while (i < n)
	{
		d[i] = s[i];
		i++;
	}
	return dest;
}

size_t ft_strlen(char *s)
{
  size_t res = 0;
  while (s[res])
	res++;
  return res;
}

int str_append_mem(char **s1, char *s2, size_t size2)
{
  size_t size1 = ft_strlen(*s1);
  char *tmp = malloc(size2 + size1 + 1);
  if (!tmp)
	return 0;
  ft_memcpy(tmp, *s1, size1);
  ft_memcpy(tmp + size1, s2, size2);
  tmp[size1 + size2] = '\0';
  free(*s1);
  *s1 = tmp;
  return 1; 
}

int str_append_str(char **s1, char *s2)
{
  return str_append_mem(s1, s2, ft_strlen(s2));
}

void *ft_memmove(void *dest, const void *src, size_t n)
{
	unsigned char		*d = (unsigned char *)dest; 
	unsigned char		*s = (unsigned char *)src;

	if (!dest && !src)
		return NULL;

	if (src < dest)
		while(n--)
			d[n] = s[n];
	else
		ft_memcpy(dest, src, n);
	return dest;
}

char *get_next_line(int fd)
{
	static char b[BUFFER_SIZE + 1] = "";
	if (fd < 0 || BUFFER_SIZE < 1)
		return NULL;
	char *ret = malloc(1);
	if (!ret)
		return NULL;
	ret[0] = '\0';
	char *tmp = ft_strchr(b, '\n');
	while(!tmp)
	{
		if (!str_append_str(&ret, b))
			return (NULL);
		int read_ret = read(fd, b, BUFFER_SIZE);
		if (read_ret == -1)
		{
			return (NULL);
			free(ret);
		}
		if (read_ret == 0)
		{
			b[0] = '\0';
			if (*ret == 0)
			{
				free(ret);
				return NULL;
			}
			return ret;
		}
		b[read_ret] = '\0';
		tmp = ft_strchr(b, '\n');
	}
	if (!str_append_mem(&ret, b, tmp - b + 1))
	{
		free(ret);
		return NULL;
	}
	ft_memmove(b, tmp + 1, ft_strlen(tmp + 1) + 1);
	return ret;
}
/*
int main(int argc, char *argv[])
{
	if (argc != 2)
		return 1;

	int		fd = open (argv[1], O_RDONLY);
	char	*line = get_next_line(fd);

	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line (fd);
	}
	return 0;
}


int	main(int ac, char *av[])
{
	if (ac != 2)
		return (1);
	int	fd = open(av[1], O_RDONLY);
	char	*line = get_next_line(fd);
	while(line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line (fd);
	}
	return (0);
}
*/