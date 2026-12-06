/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbraga-m <lbraga-m@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 19:27:17 by lbraga-m          #+#    #+#             */
/*   Updated: 2026/12/06 21:27:45 by lbraga-m         ###   ########.fr       */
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

	buffer = malloc(BUFFER_SIZE + 1);
	if (buffer == NULL)// verification
		return (NULL);
	while (has_newline(stash) == 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == -1)// verification
			return (free (stash), free (buffer), NULL);
		if (bytes_read == 0)// verification
			break ;
		buffer[bytes_read] = '\0';
		tmp = stash;
		stash = ft_strjoin(stash, buffer);
		free (tmp);
		if (stash == NULL)// verification
			return (free (buffer), NULL);
	}
	free (buffer);
	line = ft_substr(stash, 0, ft_strlen_sep(stash));
	tmp = stash;
	stash = ft_substr(stash, ft_strlen_sep(stash), ft_strlen(stash) - ft_strlen_sep(stash));
	free (tmp);
	return (line);
}
int main()
{
	char	*line;
	int		fd;

	fd = open("teste_gnl.txt", O_RDONLY);
	while (1)// laco sem condicão de parada, só sai no return
	{
		line = get_next_line(fd);
		if (line == NULL)
			return (1);
		printf("%s", line);
		free (line);
	}
	close(fd);
	return (0);
}