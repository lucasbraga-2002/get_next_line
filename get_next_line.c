/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbraga-m <lbraga-m@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 19:27:17 by lbraga-m          #+#    #+#             */
/*   Updated: 2026/12/07 22:03:54 by lbraga-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*buffer;
	char		*tmp;
	char		*line;
	ssize_t		bytes_read;

	if (fd < 0 || BUFFER_SIZE < 1 || read(fd, NULL, 0) == -1)
		return (free (stash), stash = NULL, NULL);
	buffer = malloc(BUFFER_SIZE + 1);
	if (buffer == NULL) // verification
		return (free (stash), stash = NULL, NULL);
	while (has_newline(stash) == 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == -1) // verification
			return (free (stash), stash = NULL, free (buffer), NULL);
		if (bytes_read == 0) // verification
			break ;
		buffer[bytes_read] = '\0';
		tmp = stash;
		stash = ft_strjoin(stash, buffer);
		free (tmp);
		if (stash == NULL) // verification
			return (free (buffer), NULL);
	}
	free (buffer);
	line = ft_substr(stash, 0, ft_strlen_sep(stash));
	if (line == NULL)
		return (free (stash), stash = NULL, NULL);
	tmp = stash;
	stash = ft_substr(stash, ft_strlen_sep(stash), ft_strlen(stash) - ft_strlen_sep(stash));
	if (stash == NULL && ft_strlen(tmp) - ft_strlen_sep(tmp) != 0)
		return (free (line), free (tmp), NULL);
	free (tmp);
	return (line);
}
int main(int argc, char **argv)
{
	char	*line;
	int		fd;

	if (argc != 2)
		return (1);
	fd = open(argv[1], O_RDONLY);
	if (fd == -1)
		return (1);
	while (1) // laco sem condicão de parada, só sai no return
	{
		line = get_next_line(fd);
		if (line == NULL)
			break ;
		printf("%s", line);
		free (line);
	}
	close(fd);
	return (0);
}