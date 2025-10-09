/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ergamboa <ergamboa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 14:49:29 by ergamboa          #+#    #+#             */
/*   Updated: 2025/10/08 15:25:31 by ergamboa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_strchr(const char *s, int c);
void	*ft_memcpy(void *dest, const void *src, size_t n);
char	*ft_strjoin(char const *s1, char const *s2);
size_t	ft_strlen(const char *s);

char	*read_and_stash(int fd, char *stash)
{
	char	*buffer;
	ssize_t	bytes_read;
	char	*temp;
	char	*newline_ptr;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
	{
		if (stash)
			free(stash);
		return (NULL);
	}
	bytes_read = 1;
	newline_ptr = ft_strchr(stash, '\n');
	while (!newline_ptr && bytes_read > 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
			return (free(buffer), free(stash), NULL);
		if (bytes_read == 0)
			break ;
		buffer[bytes_read] = '\0';
		temp = ft_strjoin(stash, buffer);
		free(stash);
		if (!temp)
			return (free(buffer), NULL);
		stash = temp;
		newline_ptr = ft_strchr(stash, '\n');
	}
	free(buffer);
	return (stash);
}

char	*extract_line(char *stash)
{
	char	*line;
	char	*newline_ptr;
    size_t	len;

	if (!stash || stash[0] == '\0')
		return (NULL);
	newline_ptr = ft_strchr(stash, '\n');
	if (newline_ptr)
		len = (size_t)(newline_ptr - stash) + 1; 
	else
		len = ft_strlen(stash);
	line = (char *)malloc(sizeof(char) * (len + 1));
	if (!line)
		return (NULL);
	ft_memcpy(line, stash, len);
	line[len] = '\0';
	return (line);
}

char	*clean_stash(char *stash)
{
    char    *newline_ptr;
    char    *new_stash;
    size_t  len_sobra;

    newline_ptr = ft_strchr(stash, '\n');
    if (!newline_ptr)
    {
        free(stash);
        return (NULL);
    }
    newline_ptr++;
    len_sobra = ft_strlen(newline_ptr);
    if (len_sobra == 0)
    {
        free(stash);
        return (NULL);
    }
    new_stash = (char *)malloc(sizeof(char) * (len_sobra + 1));
    if (!new_stash)
    {
        free(stash);
        return (NULL);
    }
    ft_memcpy(new_stash, newline_ptr, len_sobra);
    new_stash[len_sobra] = '\0';
    free(stash);
    return (new_stash);
}

char	*get_next_line(int fd)
{
    static char *stash;
    char        *line;

	stash = NULL
    if (fd < 0 || BUFFER_SIZE <= 0)
        if (stash)
			free(stash);
		stash = NULL;
		return (NULL);
    stash = read_and_stash(fd, stash);
    if (!stash)
        return (NULL);
    line = extract_line(stash);
	if (!line)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
    stash = clean_stash(stash);
    return (line);
}
