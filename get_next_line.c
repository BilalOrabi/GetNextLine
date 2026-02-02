/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: borabi <bilal.orabi@learner.42.tech>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/25 17:11:06 by borabi            #+#    #+#             */
/*   Updated: 2025/12/25 17:11:08 by borabi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static size_t	find_lingth_of_first_line(char *str, size_t i)
{
	if (!str)
		return (0);
	while (str[i] && str[i] != '\n')
		i++;
	if (str[i] == '\n')
		i++;
	return (i);
}

static char	*remove_first_line(char *str)
{
	char	*new_str;
	size_t	i;

	if (!str)
		return (NULL);
	i = find_lingth_of_first_line(str, 0);
	if (!str[i])
	{
		free (str);
		return (NULL);
	}
	new_str = ft_strdup(str + i);
	free(str);
	return (new_str);
}

static char	*read_the_line(char *str)
{
	char	*line;
	size_t	i;

	i = 0;
	if (!str || str[0] == '\0')
		return (NULL);
	i = find_lingth_of_first_line(str, i);
	line = (char *)malloc(i + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (str[i] && str[i] != '\n')
	{
		line[i] = str[i];
		i++;
	}
	if (str[i] == '\n')
	{
		line[i] = str[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

static char	*read_and_update_buffer(int fd, char *read_buffer)
{
	char	*read_content;
	int		read_bytes;

	read_content = (char *)malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!read_content)
		return (NULL);
	read_bytes = 1;
	while (!(ft_strchr(read_buffer, '\n')) && read_bytes != 0)
	{
		read_bytes = read(fd, read_content, BUFFER_SIZE);
		if (read_bytes == -1)
		{
			read_buffer = free_and_null(read_content, read_buffer);
			return (NULL);
		}
		read_content[read_bytes] = '\0';
		read_buffer = ft_strjoin(read_buffer, read_content);
		if (!read_buffer)
		{
			free(read_content);
			return (NULL);
		}
	}
	free(read_content);
	return (read_buffer);
}

char	*get_next_line(int fd)
{
	static char	*read_buffer;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || BUFFER_SIZE > INT_MAX)
		return (NULL);
	read_buffer = read_and_update_buffer(fd, read_buffer);
	if (!read_buffer)
		return (NULL);
	line = read_the_line(read_buffer);
	read_buffer = remove_first_line(read_buffer);
	return (line);
}
