/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenabda <abenabda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 18:39:03 by abenabda          #+#    #+#             */
/*   Updated: 2026/11/19 15:35:31 by abenabda         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*read_to_stash(int fd, char *stash)
{
	char	*buffer;
	char	*tmp;
	ssize_t	read_size;

	buffer = malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buffer)
		return (free(stash), NULL);
	read_size = 1;
	while (read_size > 0 && gnl_strlen(stash) < MAX_MOVE_LEN
		&& !ft_strchr(stash, '\n'))
	{
		read_size = read(fd, buffer, BUFFER_SIZE);
		if (read_size < 0)
			return (free(buffer), free(stash), NULL);
		buffer[read_size] = '\0';
		if (gnl_strlen(buffer) != (size_t)read_size)
			return (free(buffer), free(stash), NULL);
		tmp = ft_strjoin(stash, buffer);
		free(stash);
		stash = tmp;
		if (!stash)
			return (free(buffer), NULL);
	}
	return (free(buffer), stash);
}

static char	*extract_line(char *stash)
{
	size_t	i;
	size_t	j;
	char	*line;

	if (!stash || !stash[0])
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	line = malloc((i + 1) * sizeof(char));
	if (!line)
		return (NULL);
	j = 0;
	while (j < i)
	{
		line[j] = stash[j];
		j++;
	}
	line[j] = '\0';
	return (line);
}

static char	*trim_stash(char *stash)
{
	char	*line;
	size_t	i;

	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i])
		i++;
	line = ft_strdup(&stash[i]);
	free(stash);
	return (line);
}

int	get_next_line(int fd, char **line, char **stash)
{
	*line = NULL;
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (-1);
	if (!ft_strchr(*stash, '\n'))
		*stash = read_to_stash(fd, *stash);
	if (!*stash)
		return (-1);
	if (!**stash)
		return (0);
	*line = extract_line(*stash);
	if (!*line)
		return (-1);
	*stash = trim_stash(*stash);
	if (!*stash)
		return (free(*line), *line = NULL, -1);
	return (1);
}
