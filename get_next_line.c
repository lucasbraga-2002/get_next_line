/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbraga-m <lbraga-m@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 19:27:17 by lbraga-m          #+#    #+#             */
/*   Updated: 2026/12/08 20:40:27 by lbraga-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static	char	*read_to_stash(int fd, char	*stash)
{
	char	*buffer;
	char	*tmp;
	ssize_t	bytes_read;

	if (has_newline(stash) == 1)
		return (stash);
	buffer = malloc(BUFFER_SIZE + 1);
	if (buffer == NULL)
		return (free (stash), NULL);
	while (has_newline(stash) == 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == -1)
			return (free (stash), free (buffer), NULL);
		if (bytes_read == 0)
			break ;
		buffer[bytes_read] = '\0';
		tmp = stash;
		stash = ft_strjoin(stash, buffer);
		free (tmp);
		if (stash == NULL)
			return (free (buffer), NULL);
	}
	free (buffer);
	return (stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*tmp;
	char		*line;
	size_t		line_len;
	size_t		rest_len;

	if (fd < 0 || BUFFER_SIZE < 1 || read(fd, NULL, 0) == -1)
		return (free (stash), stash = NULL, NULL);
	stash = read_to_stash(fd, stash);
	if (stash == NULL)
		return (NULL);
	line_len = ft_strlen_sep(stash);
	rest_len = ft_strlen(stash) - line_len;
	line = ft_substr(stash, 0, line_len);
	if (line == NULL)
		return (free (stash), stash = NULL, NULL);
	tmp = stash;
	stash = ft_substr(stash, line_len, rest_len);
	if (stash == NULL && rest_len != 0)
		return (free (line), free (tmp), NULL);
	free (tmp);
	return (line);
}
/* int main(int argc, char **argv)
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
		printf("%s", line);
		free (line);
	}
	close(fd);
	return (0);
} */