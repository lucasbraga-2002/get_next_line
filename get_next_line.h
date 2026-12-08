/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbraga-m <lbraga-m@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 16:48:55 by lbraga-m          #+#    #+#             */
/*   Updated: 2026/12/08 19:25:01 by lbraga-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 4
# endif //BUFFER_SIZE

# ifndef SEPARATOR
#  define SEPARATOR '\n'
# endif

# include <fcntl.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>

char	*get_next_line(int fd);
size_t	ft_strlen(const char *s);
size_t	ft_strlen_sep(const char *s);
int		has_newline(const char *s);
char	*ft_strjoin(const char *s1, const char *s2);
char	*ft_substr(char	*str, size_t start, size_t	n);

#endif