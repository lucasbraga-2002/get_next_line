/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbraga-m <lbraga-m@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 15:34:07 by lbraga-m          #+#    #+#             */
/*   Updated: 2026/12/02 22:03:05 by lbraga-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*zapinho(int fd, char *stash)
{
	char		*buffer;
	ssize_t		bytes_read;

	buffer = malloc (BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	while (!ft_strchr(stash) && bytes_read > 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
		{
			break ;
		}
		buffer[bytes_read] = '\0';
		stash = ft_strjoin(stash, buffer);
	}
	free (buffer);
	return (stash);
}
char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;
	int			i;
	
	stash = zapinho(fd, stash);
	// printf("%s", stash);
	i = ft_strlen_sep(stash);
	line = malloc (i + 1);
	if (!line)
		return (NULL);
	stash[i] = '\0';
	i = 0;
	while (stash[i] && stash[i] != SEPARATOR)
	{
		line[i] = stash[i];
		i++;
	}
	if (stash[i] == SEPARATOR)
		line[i] = SEPARATOR;
	printf("%s", line);
	free (stash);
	return("zap");
}

int main(void)
{
	char	*line;
	int		fd;

	fd = open("teste_gnl.txt", O_RDONLY);
	line = get_next_line(fd);
	return (0);
}