/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aybareic <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/31 20:57:49 by aybareic          #+#    #+#             */
/*   Updated: 2024/12/31 22:48:35 by aybareic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*read_line(int fd, char **buffer)
{
	char	*temp;
	char	*morceau;
	int		read_bytes;

	morceau = malloc(sizeof(char) * (unsigned long) BUFFER_SIZE + 1);
	if (!morceau)
		return (NULL);
	read_bytes = 1337;
	while (!ft_chr_new_line(morceau) && read_bytes != 0)
	{
		read_bytes = read(fd, morceau, BUFFER_SIZE);
		if (read_bytes == -1)
		{
			free(morceau);
			return (NULL);
		}
		morceau[read_bytes] = 0;
		temp = ft_strjoin(*buffer, morceau);
		free(*buffer);
		*buffer = temp;
	}
	free(morceau);
	return (*buffer);
}

static char	*creat_line(char *buffer)
{
	int		i;
	char	*line;

	i = 0;
	if (!buffer[i])
		return (NULL);
	while (buffer[i] && buffer[i] != '\n')
		i++;
	line = ft_substr(buffer, 0, i + 1);
	return (line);
}

static char	*refactor_line(char **buffer)
{
	int		i;
	char	*new_buffer;

	i = 0;
	while ((*buffer)[i] && (*buffer)[i] != '\n')
		i++;
	if (!(*buffer)[i])
	{
		free(*buffer);
		*buffer = NULL;
		return (NULL);
	}
	new_buffer = ft_substr(*buffer, i + 1, ft_strlen(*buffer) - i);
	free(*buffer);
	*buffer = NULL;
	return (new_buffer);
}

char	*get_next_line(int fd)
{
	char		*line;
	static char	*buffer[1024];

	if (fd < 0 || BUFFER_SIZE == 0)
		return (NULL);
	buffer[fd] = read_line(fd, &buffer[fd]);
	if (!buffer[fd])
		return (NULL);
	line = creat_line(buffer[fd]);
	buffer[fd] = refactor_line(&buffer[fd]);
	return (line);
}
/*
#include <stdio.h>
int main()
{
	int fd = open("./a.out", O_RDONLY);
	int fd1 = open("analyse.txt", O_RDONLY);

	char *line;
	char *line1;

	while ((line = get_next_line(fd)) != NULL)
	{
		printf("%s", line);
		free(line);
	}
	while ((line1 = get_next_line(fd1)) != NULL)
	{
		printf("%s", line1);
		free(line1);
	}
	close(fd);
	close(fd1);
	return (0);
}*/
/*
int main()
{
	int fd = open("analyse_bonus.txt", O_RDONLY);
	int fd1 = open("analyse.txt", O_RDONLY);
	char *line;

	line = get_next_line(fd);
		printf("%s", line);
		free(line);
	line = get_next_line(fd1);
		printf("%s", line);
		free(line);
	line = get_next_line(fd);
		printf("%s", line);
		free(line);
	line = get_next_line(fd1);
		printf("%s", line);
		free(line);

	close (fd);
	close (fd1);
}*/
