/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aybareic <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 10:57:41 by aybareic          #+#    #+#             */
/*   Updated: 2025/01/05 21:30:45 by aybareic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_line(int fd, char *buffer)
{
	char	*morceau;
	char	*temp;
	int		read_bytes;

	temp = NULL;
	morceau = malloc(sizeof(char) * ((unsigned long) BUFFER_SIZE + 1));
	if (!morceau)
		return (NULL);
	read_bytes = 1;
	while (!ft_chr_new_line(buffer) && read_bytes != 0)
	{
		read_bytes = read(fd, morceau, BUFFER_SIZE);
		if (read_bytes == -1)
		{
			free(morceau);
			return (NULL);
		}
		morceau[read_bytes] = '\0';
		temp = ft_strjoin(buffer, morceau);
		free(buffer);
		buffer = temp;
	}
	free(morceau);
	return (buffer);
}

static char	*create_line(char *buffer)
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

static char	*refactor_line(char *buffer)
{
	int		i;
	char	*new_buffer;

	i = 0;
	while (buffer[i] && buffer[i] != '\n')
		i++;
	if (!buffer[i])
	{
		free(buffer);
		buffer = NULL;
		return (NULL);
	}
	new_buffer = ft_substr(buffer, i + 1, ft_strlen(buffer) - i);
	free(buffer);
	buffer = NULL;
	return (new_buffer);
}

char	*get_next_line(int fd)
{
	char		*line;
	static char	*buffer;

	if (fd < 0 || BUFFER_SIZE == 0)
		return (NULL);
	buffer = read_line(fd, buffer);
	if (!buffer)
		return (NULL);
	line = create_line(buffer);
	buffer = refactor_line(buffer);
	return (line);
}
/*
#include <stdio.h>
int main()
{
	int fd = open("analyse_bonus.txt", O_RDONLY);
	char *line;

	while ((line = get_next_line(fd)) != NULL)
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
	return (0);
}*/
/*
int main()
{
    int     fd;
     char *line;
   	fd =  open("/home/aybareic/Desktop/get_next_line/analyse.txt", O_RDONLY);
    //write(fd, "AAAA", 4);
   // printf("%d\n", fd);
   	
	 while((line = get_next_line(fd)))
	 {
	 	printf("%s", line);
	 	free(line);
	 }
	 close(fd);
	 printf("%s", line = get_next_line(fd));
	 free(line);
	 line = NULL;

	//printf("%s", line = get_next_line(fd));
	//free(line);
	//printf("%s", line = get_next_line(fd));
	//free(line);
//	printf("%s", get_next_line(fd));
	printf("%d\n", fd);
	line = get_next_line(fd);
	printf("%s", line);
	close(fd);
	fd =  open("/home/aybareic/Desktop/get_next_line/text1.txt", O_RDONLY);
	printf("%d\n", fd);
	line = get_next_line(fd);
	printf("%s", line);
	free(line);
		return (0);
	//printf("%s",	get_next_line(fd));
	//printf("%s",	get_next_line(fd));
}*/
