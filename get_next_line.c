/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anasufi <anasufi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 20:01:32 by anasufi           #+#    #+#             */
/*   Updated: 2025/12/14 00:16:37 by anasufi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	update_stash(char **ptr_stash)
{
	char	*temp;

	temp = ft_strdup(ft_strchr(*ptr_stash, '\n') + 1);
	free(*ptr_stash);
	*ptr_stash = temp;
}

char	*read_to_stash(char *stash, char *buff)
{
	char	*temp;
	int		len;

	len = 0;
	temp = NULL;
	if (stash)
	{
		temp = ft_strdup(stash);
		free(stash);
		len = ft_strlen(temp) + ft_strlen(buff);
		stash = malloc(len + 1);
		if (stash == NULL)
			return (NULL);
		ft_memcpy(stash, temp, ft_strlen(temp) + 1);
		stash[ft_strlen(temp)] = '\0';
		ft_memcpy(ft_strchr(stash, '\0'), buff, ft_strlen(buff));
		stash[len] = '\0';
		free(temp);
	}
	else if (!stash)
	{
		stash = ft_strdup(buff);
	}
	return (stash);
}

char	*extract_line(char **ptr_stash, char **ptr_buff, ssize_t n)
{
	char	*line;

	line = NULL;
	if (*ptr_stash && **ptr_stash && n == 0)
	{
		line = ft_strdup(*ptr_stash);
		free(*ptr_stash);
		*ptr_stash = NULL;
		free(*ptr_buff);
		*ptr_buff = NULL;
		return (line);
	}
	if (ft_strchr(*ptr_stash, '\n') != NULL)
	{
		line = ft_substr(*ptr_stash, 0, (ft_strlen(*ptr_stash)
					- ft_strlen(ft_strchr(*ptr_stash, '\n'))) + 1);
		update_stash(ptr_stash);
		return (line);
	}
	free(*ptr_stash);
	*ptr_stash = NULL;
	free(*ptr_buff);
	*ptr_buff = NULL;
	return (NULL);
}

char	*get_next_line(int fd)
{
	char		*buff;
	static char	*stash;
	ssize_t		bytes_read;

	buff = NULL;
	bytes_read = 1;
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	while (bytes_read != 0)
	{
		if (stash && ft_strchr(stash, '\n') != NULL)
			return (extract_line(&stash, &buff, bytes_read));
		buff = malloc(BUFFER_SIZE + 1);
		if (buff == NULL)
			return (NULL);
		bytes_read = read(fd, buff, BUFFER_SIZE);
		if (bytes_read <= 0)
			break ;
		buff[bytes_read] = '\0';
		stash = read_to_stash(stash, buff);
		free(buff);
		buff = NULL;
	}
	return (extract_line(&stash, &buff, bytes_read));
}

// int	main(void)
// {
// 	int		fd;
// 	char	*string;

// 	fd = 0;
// 	string = NULL;
// 	fd = open("./file.txt", O_RDONLY);
// 	if (fd < 0)
// 		return (1);
// 	string = get_next_line(fd);
// 	while (string != NULL)
// 	{
// 		printf("%s", string);
// 		string = get_next_line(fd);
// 	}
// 	free(string);
// 	return (0);
// }
