/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbraga-m <lbraga-m@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 19:27:17 by lbraga-m          #+#    #+#             */
/*   Updated: 2026/12/04 21:34:52 by lbraga-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*buffer;
	char		*tmp;
	ssize_t		bytes_read;

	buffer = malloc(BUFFER_SIZE + 1);
	if (buffer == NULL)// verification
		return (NULL);
	bytes_read = read(fd, buffer, BUFFER_SIZE);
	if (bytes_read == -1)// verification
		return (free (buffer), NULL);
	buffer[bytes_read] = '\0';
	tmp = stash;
	stash = ft_strjoin(stash, buffer);
	if (stash == NULL)// verification
		return (free (tmp), free (buffer), NULL);
	
	free (buffer);
	free (tmp);
	return (stash);
}
int main()
{
	char	*line;
	int		fd;

	fd = open("teste_gnl.txt", O_RDONLY);
	line = get_next_line(fd);
	if (line == NULL)
		return (1);
	printf("%s\n", line);
	close(fd);
	return (0);
}