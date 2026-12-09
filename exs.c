/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exs.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbraga-m <lbraga-m@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 18:36:01 by lbraga-m          #+#    #+#             */
/*   Updated: 2026/12/09 19:36:19 by lbraga-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "get_next_line.h"

char	*gnl_memcapacity(char *stash, char *buffer)
{
char	*tmp;
size_t	len;
size_t	capacity;
size_t	bytes_read;

len = 7;
capacity = 16;
bytes_read = 4;
if (capacity - len < bytes_read)
	while (capacity < bytes_read + len)
		capacity = capacity * 2;
tmp = malloc(capacity + 1);
if (tmp == NULL)
	return (free (stash), NULL);
size_t	i = 0;
while (i < len)
	{
	tmp[i] = stash[i];
	i++;
	}
tmp[i] = '\0';
free (stash);
stash = tmp;

i = 0;
while (i < bytes_read)
{
	stash[i + len] = buffer[i];
	i++;
}
len = i + len;
stash[len] = '\0';
}