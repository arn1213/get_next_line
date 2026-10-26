/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arendo <arendo@student.42tokyo.jp>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 12:27:14 by arendo            #+#    #+#             */
/*   Updated: 2026/10/21 14:05:14 by arendo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*extract_line(char **stash, size_t line_len)
{
	char	*line;
	size_t	i;

	line = malloc(sizeof(char) * line_len + 1);
	if (!line)
	{
		free(*stash);
		*stash = NULL;
		return (NULL);
	}
	i = 0;
	while ((*stash)[i] && (*stash)[i] != '\n')
	{
		line[i] = (*stash)[i];
		i++;
	}
	if ((*stash)[i] == '\n')
	{
		line[i] = '\n';
		i++;
	}
	line[i] = '\0';
	return (line);
}

static char	*create_stash(char *stash, char *buf, size_t stash_len, size_t buf_len)
{
	char	*new_stash;
	size_t	i;
	size_t	j;

	new_stash = malloc(sizeof(char) * (stash_len + buf_len + 1));
	if (!new_stash)
		return (NULL);
	i = 0;
	j = 0;
	while (stash && stash[i])
	{
		new_stash[i] = stash[i];
		i++;
	}
	while (buf && buf[j])
	{
		new_stash[i + j] = buf[j];
		j++;
	}
	new_stash[i + j] = '\0';
	return (new_stash);
}


static char	*append_to_stash(char *stash, char *buf)
{
	size_t	stash_len;
	size_t	buf_len;
	char	*new_stash;

	stash_len = ft_strlen(stash);
	buf_len = ft_strlen(buf);
	if (SIZE_MAX - buf_len - 1 < stash_len)
	{
		free(stash);
		return (NULL);
	}
	new_stash = create_stash(stash, buf, stash_len, buf_len);
	free(stash);
	return (new_stash);
}

static char	*read_to_stash(int fd, char *buf, char *stash)
{
	ssize_t		bytes_read;

	while (1)
	{
		bytes_read = read_to_buf(fd, buf);
		if (bytes_read == -1)
		{
			free(stash);
			return (NULL);
		}
		if (!bytes_read)
			break;
		stash = append_to_stash(stash, buf);
		if (!stash)
			return (NULL);
		if (has_newline(stash) != -1)
			break;
	}
	return (stash);
}

char *get_next_line(int fd)
{
	char		*buf;
	static char *stash;
	char		*line;

	if (BUFFER_SIZE <= 0)
		return (NULL);
	buf = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if  (!buf)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	if (has_newline(stash) == -1)
		stash = read_to_stash(fd, buf, stash);
	free(buf);
	if (!stash || !stash[0])
		return (NULL);
	line = extract_line(&stash, get_line_len(stash));
	if (line)
		stash = trim_stash(&stash, get_line_len(stash));
	return (line);
}