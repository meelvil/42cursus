/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 15:30:50 by edolemai          #+#    #+#             */
/*   Updated: 2026/12/14 11:41:29 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/get_next_line_bonus.h"

char	*ft_free(char **stash)
{
	free(*stash);
	*stash = NULL;
	return (NULL);
}

static char	*ft_checkstash(ssize_t bytes_read, char **stash)
{
	char	*new_stash;

	if (bytes_read == -1)
	{
		free(*stash);
		*stash = NULL;
		return (NULL);
	}
	if (bytes_read == 0)
	{
		if (!*stash || !**stash)
		{
			free(*stash);
			*stash = NULL;
			return (NULL);
		}
		new_stash = ft_substr(*stash, 0, ft_strlen(*stash));
		if (!new_stash)
			return (ft_free(stash));
		free(*stash);
		*stash = NULL;
		return (new_stash);
	}
	return (*stash);
}

static char	*ft_checkline(char **stash, char *line)
{
	size_t	len;
	char	*new_stash;

	len = 0;
	while ((*stash)[len] && (*stash)[len] != '\n')
		len++;
	line = ft_substr(*stash, 0, len + 1);
	if (!line)
		return (NULL);
	new_stash = ft_substr(*stash, len + 1, ft_strlen(*stash) - (len + 1));
	if (!new_stash)
	{
		free(line);
		return (ft_free(stash));
	}
	if (!*new_stash)
	{
		free(new_stash);
		new_stash = NULL;
	}
	free(*stash);
	*stash = new_stash;
	return (line);
}

static char	*ft_read_loop(int fd, char **stash, char *buffer)
{
	ssize_t	bytes_read;
	char	*new_stash;

	while (!*stash || !ft_strchr(*stash, '\n'))
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read <= 0)
			return (ft_checkstash(bytes_read, stash));
		buffer[bytes_read] = '\0';
		new_stash = ft_strjoin(*stash, buffer);
		if (!new_stash)
			return (ft_free(stash));
		free(*stash);
		*stash = new_stash;
	}
	return (ft_checkline(stash, NULL));
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*buffer;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (ft_free(&stash));
	buffer = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buffer)
		return (NULL);
	line = ft_read_loop(fd, &stash, buffer);
	free(buffer);
	return (line);
}
