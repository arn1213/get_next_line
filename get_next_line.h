/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arendo <arendo@student.42tokyo.jp>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 10:38:04 by arendo            #+#    #+#             */
/*   Updated: 2026/10/26 13:25:58 by arendo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# include <unistd.h>
# include <stdlib.h>
# include <stdint.h>
# include <stddef.h>

char	*get_next_line(int fd);
size_t	ft_strlen(char *str);
size_t	get_line_len(char *str);
ssize_t	read_to_buf(int fd, char *buf);
ssize_t	has_newline(char *str);
char	*trim_stash(char **stash, size_t line_len);

#endif
