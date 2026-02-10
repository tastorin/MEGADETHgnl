/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tastorin <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 16:14:13 by tastorin          #+#    #+#             */
/*   Updated: 2026/01/20 16:14:13 by tastorin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *str)
{
	int	size;

	size = 0;
	if (!str)
		return (0);
	while (*(str + size))
		size++;
	return (size);
}

size_t	ft_strlcpy(char *dst, const char *src, size_t size)
{
	size_t	lenght;

	lenght = ft_strlen(src);
	if (dst == NULL || src == NULL || !size)
		return (lenght);
	while (*src && --size)
		*dst++ = *src++;
	*dst = '\0';
	return (lenght);
}

char	*ft_strchr(const char *s, int c)
{
	if (!s)
		return (NULL);
	while (*s)
	{
		if (*(unsigned char *)s == (unsigned char)c)
			return ((char *)s);
		s++;
	}
	if (*(unsigned char *)s == (unsigned char)c)
		return ((char *)s);
	else
		return (NULL);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	i;
	size_t	j;
	char	*fusion;

	i = 0;
	j = 0;
	if ((s1 == NULL) && (s2 == NULL))
		return (NULL);
	fusion = malloc((ft_strlen(s1) + ft_strlen(s2) + 1) * sizeof(char));
	if (fusion == NULL)
		return (NULL);
	while (i < ft_strlen(s1))
	{
		fusion[i] = s1[i];
		i++;
	}
	while (j < ft_strlen(s2))
		fusion[i++] = s2[j++];
	fusion[i] = '\0';
	return (fusion);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	s_len;
	char	*substring;

	if (!s)
		return (NULL);
	s_len = ft_strlen(s);
	substring = malloc((len + 1) * sizeof(char));
	if (!substring)
		return (NULL);
	if (start > s_len)
	{
		substring[0] = 0;
		return (substring);
	}
	else if (len > s_len - start)
		len = s_len - start;
	ft_strlcpy(substring, s + start, (len + 1));
	return (substring);
}
