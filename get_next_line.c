/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anasufi <anasufi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 20:01:32 by anasufi           #+#    #+#             */
/*   Updated: 2025/11/26 07:50:04 by anasufi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 1024
#endif

static char	*append_buf(char *stash, char *buf)
{
	if (!stash)
		return (ft_strdup(buf));
	return (ft_strjoin(stash, buf));
}

static char	*read_to_stash(int fd, char *stash)
{
	char	*buf;
	ssize_t	bytes_read;
	char	*tmp;

	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (NULL);
	bytes_read = 1;
	while (bytes_read > 0 && (!stash || !ft_strchr(stash, '\n')))
	{
		bytes_read = read(fd, buf, BUFFER_SIZE);
		if (bytes_read <= 0)
			break ;
		buf[bytes_read] = '\0';
		tmp = append_buf(stash, buf);
		if (!tmp)
			return (free(buf), free(stash), NULL);
		free(stash);
		stash = tmp;
	}
	free(buf);
	if (bytes_read < 0)
		return (free(stash), NULL);
	return (stash);
}

static char	*extract_line(char *stash)
{
	char	*newline_pos;
	size_t	len;

	if (!stash)
		return (NULL);
	newline_pos = ft_strchr(stash, '\n');
	if (newline_pos)
	{
		len = (size_t)(newline_pos - stash) + 1;
		return (ft_substr(stash, 0, len));
	}
	return (ft_strdup(stash));
}

static char	*update_stash(char *stash)
{
	char	*newline_pos;
	size_t	len;
	char	*new_stash;

	if (!stash)
		return (NULL);
	newline_pos = ft_strchr(stash, '\n');
	if (newline_pos)
	{
		len = (size_t)(newline_pos - stash) + 1;
		new_stash = ft_substr(stash, len, ft_strlen(stash) - len);
		free(stash);
		return (new_stash);
	}
	free(stash);
	return (NULL);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = read_to_stash(fd, stash);
	if (!stash || !*stash)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	line = extract_line(stash);
	stash = update_stash(stash);
	return (line);
}
