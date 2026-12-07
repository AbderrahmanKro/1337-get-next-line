/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-hair <ael-hair@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:03:09 by ael-hair          #+#    #+#             */
/*   Updated: 2026/12/07 10:09:35 by ael-hair         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);

	stash = ft_fill(fd, stash);
	if (!stash)
		return (NULL);
	if (!stash[0])
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	line = ft_extract(stash);
	if (!line)
	{
		free (stash);
		stash = NULL;
		return (NULL);
	}
	stash = ft_trim(stash);
	return (line);
}

char	*ft_fill(int fd, char *stash)
{
	char	*buffer;
	int		bytes;

	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
	{
		return (ft_free_null(stash));
	}
	bytes = 1;
	while (bytes > 0 && (!ft_strchr(stash, '\n')))
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes < 0)
		{
			free(buffer);
			return (ft_free_null(stash));
		}
		buffer[bytes] = '\0';
		stash = ft_strjoin(stash, buffer);
		if (!stash)
			return (ft_free_null(buffer));
	}
	free(buffer);
	return (stash);
}

char	*ft_extract(char *stash)
{
	size_t	len;
	size_t	i;
	char	*line;

	len = 0;
	while (stash[len] && stash[len] != '\n')
	{
		len++;
	}
	if (stash[len] == '\n')
	{
		len++;
	}
	line = malloc(len + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (i < len)
	{
		line[i] = stash[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

char	*ft_trim(char *stash)
{
	size_t	i;
	size_t	j;
	char	*rest;

	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (!stash[i] || !stash[i + 1])
	{
		free(stash);
		return (NULL);
	}
	rest = malloc(ft_strlen(stash) - i);
	if (!rest)
	{
		free(stash);
		return (NULL);
	}
	i++;
	j = 0;
	while (stash[i])
		rest[j++] = stash[i++];
	rest[j] = '\0';
	free(stash);
	return (rest);
}
