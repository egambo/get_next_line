/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_get_next_line.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ergamboa <ergamboa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 11:43:12 by egamboa-          #+#    #+#             */
/*   Updated: 2025/10/13 14:25:00 by ergamboa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include "get_next_line.h"
int	main(void)
{
	int		fd;
	char	*line;

	// fd = 1;
	// line = get_next_line(fd);
	// printf("%s", line);
	// free(line);
    
	fd = open("test.txt", O_RDONLY);
	if (fd < 0) 
	{
		printf("Error opening file\n");
		return 1;
	}
	while ((line = get_next_line(fd)) != NULL) 
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
	return 0;
}