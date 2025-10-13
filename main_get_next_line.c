/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_get_next_line.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egamboa- <eric@gamboas.info>               +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 11:43:12 by egamboa-          #+#    #+#             */
/*   Updated: 2025/10/13 11:43:12 by egamboa-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int main(void)
{
    int   fd;
    char *line;

    fd = open("test.txt", O_RDONLY);
    if (fd < 0)
        return (printf("Error opening file\n"), 1);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}