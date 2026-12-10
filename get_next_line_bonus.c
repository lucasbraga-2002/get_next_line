/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbraga-m <lbraga-m@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 19:27:17 by lbraga-m          #+#    #+#             */
/*   Updated: 2026/12/10 21:02:42 by lbraga-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*update_stash(char *stash, char *buffer)
{
	char	*tmp;

	tmp = stash;
	stash = ft_strjoin(stash, buffer);
	free(tmp);
	return (stash);
}

static	char	*read_to_stash(int fd, char	*stash)
{
	char	*buffer;
	ssize_t	bytes_read;

	if (has_newline(stash))
		return (stash);
	buffer = malloc(BUFFER_SIZE + 1);
	if (buffer == NULL)
		return (free (stash), NULL);
	buffer[0] = '\0';
	while (!has_newline(buffer))
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == -1)
			return (free (stash), free (buffer), NULL);
		if (bytes_read == 0)
			break ;
		buffer[bytes_read] = '\0';
		stash = update_stash(stash, buffer);
		if (stash == NULL)
			return (free (buffer), NULL);
	}
	free (buffer);
	return (stash);
}

char	*get_next_line(int fd)
{
	static char	*stash[FD_MAX];
	char		*tmp;
	char		*line;
	size_t		line_len;
	size_t		rest_len;

	if (fd < 0 || fd >= FD_MAX)
		return (NULL);
	if (BUFFER_SIZE < 1 || read(fd, NULL, 0) == -1)
		return (free (stash[fd]), stash[fd] = NULL, NULL);
	stash[fd] = read_to_stash(fd, stash[fd]);
	if (stash[fd] == NULL)
		return (NULL);
	line_len = ft_strlen_sep(stash[fd]);
	rest_len = ft_strlen(stash[fd]) - line_len;
	line = ft_substr(stash[fd], 0, line_len);
	if (line == NULL)
		return (free (stash[fd]), stash[fd] = NULL, NULL);
	tmp = stash[fd];
	stash[fd] = ft_substr(stash[fd], line_len, rest_len);
	if (stash[fd] == NULL && rest_len != 0)
		return (free (line), free (tmp), NULL);
	free (tmp);
	return (line);
}

/*
# include <fcntl.h>
# include <stdio.h>

int main(int argc, char **argv)
{
	char	*line;
	int		fd;

	if (argc != 2)
		return (1);
	fd = open(argv[1], O_RDONLY);
	if (fd == -1)
		return (1);
	while (1) // laco sem condicão de parada, só sai no break.
	{
		line = get_next_line(fd);
		if (line == NULL)
			break ;
		usleep(10000);
		printf("%s", line);
		free (line);
	}
	close(fd);
	return (0);
} */