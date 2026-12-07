/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-hair <ael-hair@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:03:06 by ael-hair          #+#    #+#             */
/*   Updated: 2026/12/07 10:04:35 by ael-hair         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

char	*get_next_line(int fd);
char	*ft_fill(int fd, char *stash);
char	*ft_extract(char *stash);
char	*ft_trim(char *stash);
size_t	ft_strlen(const char *s);
char	*ft_strchr(const char *s, int c);
char	*ft_free_null(char *ptr);
char	*ft_strjoin(char *s1, char *s2);
#endif