/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbraga-m <lbraga-m@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 16:48:55 by lbraga-m          #+#    #+#             */
/*   Updated: 2026/12/02 21:38:58 by lbraga-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define 	GET_NEXT_LINE_H

# ifndef	BUFFER_SIZE
#  define	BUFFER_SIZE 100
# endif //BUFFER_SIZE

# ifndef	SEPARATOR
#  define	SEPARATOR '\n'
# endif

#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

char	*get_next_line(int fd);
size_t	ft_strlen(const char *s);
size_t	ft_strlen_sep(const char *s);
int		ft_strchr(const char *s);
char	*ft_strjoin(char *s1, const char *s2);

#endif