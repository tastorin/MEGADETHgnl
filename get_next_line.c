/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tastorin <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 16:11:23 by tastorin          #+#    #+#             */
/*   Updated: 2026/01/20 16:11:23 by tastorin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

//#include <stdio.h>
#include "get_next_line.h"

static char	*read_until_nl(int fd, char *stash)
{
	char	*buf;
	char	*tmp;
	ssize_t	readed;

	buf = malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buf)
		return (NULL);
	readed = 1;
	while ((stash == NULL || !ft_strchr(stash, '\n')) && readed > 0)
	{
		readed = read(fd, buf, BUFFER_SIZE);
		if (readed < 0)
		{
			free(buf);
			free(stash);
			return (NULL);
		}
		buf[readed] = '\0';
		tmp = stash;
		stash = ft_strjoin(stash, buf);
		free(tmp);
	}
	free(buf);
	return (stash);
}

static char	*extract_line(char *stash)
{
	size_t	i;

	i = 0;
	if (!stash || !stash[0])
		return (NULL);
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	return (ft_substr(stash, 0, i));
}

static char	*clean_stash(char *stash)
{
	size_t	i;
	char	*new;

	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (!stash[i])
	{
		free(stash);
		return (NULL);
	}
	new = ft_substr(stash, i + 1, ft_strlen(stash) - i - 1);
	free(stash);
	return (new);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0)
		return (NULL);
	if (BUFFER_SIZE <= 0)
		return (NULL);
	stash = read_until_nl(fd, stash);
	if (!stash)
		return (NULL);
	if (!stash[0])
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	line = extract_line(stash);
	stash = clean_stash(stash);
	return (line);
}

/*
int	main(void)
{
	int		fd;
	char	*line;
	fd = open("file.txt", O_CREAT | O_RDWR);
	line = get_next_line(fd);
	write(fd, "Hello, World!\nThis is a test file.\nHave a nice day!\n",  52);

		printf("%s", line);
		free(line);

	return (0);
}
*/
// int	main(void)
// {
// 	int		fd;
// 	char	*line;
// 	fd = open("file.txt", O_CREAT | O_RDWR );
// 	//write(fd, "Hello, World!\n", 14);

// 	// reset cursore all'inizio (solo per test!)
// 	//lseek(fd, 0, SEEK_SET);
// 	line = get_next_line(fd);
// 	while(line != NULL)
// 	{
// 		printf("%s", line);
// 		free(line);
// 		line = get_next_line(fd);
// 	}
// 	free(line);
// 	// while ((line = get_next_line(fd)))
// 	// {
// 	// 	printf("%s", line);
// 	// 	free(line);
// 	// }

// 	return (0);
// }
