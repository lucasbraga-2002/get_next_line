/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbraga-m <lbraga-m@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 16:48:55 by lbraga-m          #+#    #+#             */
/*   Updated: 2026/11/27 17:12:12 by lbraga-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define 	GET_NEXT_LINE_H

# ifndef	BUFFER_SIZE
#  define	BUFFER_SIZE 4
# endif //BUFFER_SIZE

#include <unistd.h>
#include <stdlib.h>

char	*get_next_line(int fd);

#endif