/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arendo <arendo@student.42tokyo.jp>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 14:06:04 by arendo            #+#    #+#             */
/*   Updated: 2026/10/21 14:06:38 by arendo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(char *str)
{
	size_t	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i])
		i++;
	return (i);
}

size_t	get_line_len(char *str)
{
	size_t	i;

	i = 0;
	while (str[i] && str[i] != '\n')
		i++;
	if (str[i] == '\n')
		i++;
	return (i);
}

ssize_t	read_to_buf(int fd, char *buf)
{
	ssize_t	bytes_read;

	bytes_read = read(fd, buf, BUFFER_SIZE);
	if (bytes_read <= 0)
		return (bytes_read);
	buf[bytes_read] = '\0';
	return (bytes_read);
}

ssize_t	has_newline(char *str)
{
	ssize_t	i;

	i = 0;
	while (str && str[i])
	{
		if (str[i] == '\n')
			return (i);
		i++;
	}
	return (-1);
}

char	*trim_stash(char **stash, size_t line_len)
{
	char	*temp;
	size_t	i;

	i = 0;
	while ((*stash)[i + line_len])
		i++;
	if (i)
		temp = malloc(sizeof(char) * (i + 1));
	if (!i || !temp)
	{
		free(*stash);
		*stash = NULL;
		return (NULL);
	}
	i = 0;
	while ((*stash)[i + line_len])
	{
		temp[i] = (*stash)[i + line_len];
		i++;
	}
	free(*stash);
	temp[i] = '\0';
	return (temp);
}
