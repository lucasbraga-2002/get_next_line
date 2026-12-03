/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbraga-m <lbraga-m@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 15:34:07 by lbraga-m          #+#    #+#             */
/*   Updated: 2026/12/03 21:47:44 by lbraga-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*zap(int fd, char *stash)
{
	char		*buffer;
	ssize_t		bytes_read;

	buffer = malloc (BUFFER_SIZE + 1);
	bytes_read = 1;
	if (buffer == NULL)
		return (free(buffer), NULL);
	while (!has_newline(stash) && bytes_read > 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
		{
			free (buffer);
			free (stash);
			return (NULL);
		}
		buffer[bytes_read] = '\0';
		stash = ft_strjoin(stash, buffer);
		if (stash == NULL)
			return (NULL);
	}
	free (buffer);
	return (stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;
	int			i;
	
	// printf("%p\n", stash);
	stash = zap(fd, stash);
	// printf("%p\n", stash);
	i = ft_strlen_sep(stash);
	line = malloc (i + 1);
	if (!line)
		return (NULL);
	/* stash[i] = '\0'; */
	i = 0;
	while (stash[i] && stash[i] != SEPARATOR)
	{
		line[i] = stash[i];
		i++;
	}
	if (stash[i] == SEPARATOR)
		line[i] = SEPARATOR;
	free (stash);
	return(line);
}

int main(void)
{
	char	*line;
	int		fd;

	fd = open("teste_gnl.txt", O_RDONLY);
	line = get_next_line(fd);
	int	i = 0;
	while(i < 6)
	{
		printf("Aqyui %s", line = get_next_line(fd));
		free(line);
		i++;
	}
	return (0);
}