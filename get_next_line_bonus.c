/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idaitihy <idaitihy@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 14:42:53 by idaitihy          #+#    #+#             */
/*   Updated: 2026/12/12 15:18:21 by idaitihy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*ft_free(char *s1, char *s2)
{
	if (s1)
		free(s1);
	if (s2)
		free(s2);
	return (NULL);
}

char	*ft_read(int fd, char *str)
{
	char	*buffer;
	ssize_t	read_byts;

	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (ft_free(str, NULL));
	read_byts = 1;
	while (ft_strchr(str) == -1 && read_byts != 0)
	{
		read_byts = read(fd, buffer, BUFFER_SIZE);
		if (read_byts == -1)
			return (ft_free(str, buffer));
		buffer[read_byts] = '\0';
		str = ft_strjoin(str, buffer);
		if (!str)
			return (ft_free(buffer, NULL));
	}
	free(buffer);
	return (str);
}

char	*ft_line(char *str)
{
	size_t	i;
	char	*buff;

	i = 0;
	if (!str || str[0] == '\0')
		return (NULL);
	while (str[i] != '\0' && str[i] != '\n')
		i++;
	if (str[i] == '\n')
		i++;
	buff = malloc(i + 1);
	if (!buff)
		return (NULL);
	i = 0;
	while (str[i] != '\0' && str[i] != '\n')
	{
		buff[i] = str[i];
		i++;
	}
	if (str[i] == '\n')
		buff[i++] = '\n';
	buff[i] = '\0';
	return (buff);
}

char	*ft_clean(char *str)
{
	size_t	i;
	size_t	j;
	char	*buff;

	if (!str)
		return (NULL);
	i = 0;
	while (str[i] != '\0' && str[i] != '\n')
		i++;
	if (str[i] == '\0' || str[i + 1] == '\0')
		return (ft_free(str, NULL));
	i++;
	buff = malloc(ft_strlen(str) - i + 1);
	if (!buff)
		return (ft_free(str, NULL));
	j = 0;
	while (str[i] != '\0')
	{
		buff[j] = str[i];
		j++;
		i++;
	}
	buff[j] = '\0';
	free(str);
	return (buff);
}

char	*get_next_line(int fd)
{
	static char	*stash[FD_MAX];
	char		*line;

	if (fd < 0 || fd >= FD_MAX || BUFFER_SIZE <= 0)
		return (NULL);
	stash[fd] = ft_read(fd, stash[fd]);
	line = ft_line(stash[fd]);
	if (!line)
	{
		free(stash[fd]);
		stash[fd] = NULL;
		return (NULL);
	}
	stash[fd] = ft_clean(stash[fd]);
	return (line);
}
