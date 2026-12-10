/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbraga-m <lbraga-m@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 16:48:17 by lbraga-m          #+#    #+#             */
/*   Updated: 2026/12/10 21:06:35 by lbraga-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s && s[i])
		i++;
	return (i);
}

size_t	ft_strlen_sep(const char *s)
{
	size_t	i;

	i = 0;
	while (s && s[i] && (s[i] != SEPARATOR))
		i++;
	if (s && s[i] && s[i] == SEPARATOR)
		i++;
	return (i);
}

int	has_newline(const char *s)
{
	size_t	i;

	if (s == NULL)
		return (0);
	i = 0;
	while (s[i] != '\0')
	{
		if (s[i] == SEPARATOR)
			return (1);
		i++;
	}
	return (0);
}

char	*ft_strjoin(const char *s1, const char *s2)
{
	char	*join;
	size_t	i;
	size_t	j;

	join = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
	if (!join)
		return (NULL);
	i = 0;
	while (s1 != NULL && s1[i] != '\0')
	{
		join[i] = s1[i];
		i++;
	}
	j = 0;
	while (s2 != NULL && s2[j] != '\0')
	{
		join[i + j] = s2[j];
		j++;
	}
	join[i + j] = '\0';
	return (join);
}

char	*ft_substr(char	*str, size_t start, size_t	n)
{
	char	*new;
	size_t	s_len;
	size_t	i;

	if (!str)
		return (NULL);
	s_len = ft_strlen(str);
	if (start >= s_len)
		return (NULL);
	if (n > s_len - start)
		n = s_len - start;
	new = malloc (n + 1);
	if (new == NULL)
		return (NULL);
	i = 0;
	while (i < n)
	{
		new[i] = str[start];
		i++;
		start ++;
	}
	new[i] = '\0';
	return (new);
}
