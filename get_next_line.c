/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yorimek <yorimek@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 14:13:23 by root              #+#    #+#             */
/*   Updated: 2025/11/18 17:35:58 by yorimek          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	ft_check_new_lign(char *temp, char c)
{
	if (!temp)
		return (0);
	while (*temp)
	{
		if (*temp == c)
			return (1);
		temp++;
	}
	return (0);
}

void	ft_gnl_cleanup(char **temp)
{
	if (*temp)
	{
		free(*temp);
		*temp = NULL;
	}	
}

char	*ft_gnl_read(char *temp, int fd, char *buff)
{
	ssize_t	n_bytes;

	n_bytes = 1;
	while (n_bytes && !ft_check_new_lign(temp, '\n'))
	{
		n_bytes = read(fd, buff, BUFFER_SIZE);
		if (n_bytes < 0)
		{
			free(buff);
			ft_gnl_cleanup(&temp);
			if (temp)
				free (temp);
			return (NULL);
		}
		buff[n_bytes] = '\0';
		temp = ft_gnl_join(temp, buff);
		if (!temp)
		{
			free(buff);
			return (NULL);
		}
	}
	free(buff);
	return (temp);
}

char	*get_next_line(int fd)
{
	static char	*temp;
	char		*lign;
	char		*buff;

	lign = NULL;
	if (fd < 0 || BUFFER_SIZE < 1)
	{
		ft_gnl_cleanup(&temp);
		return (NULL);
	}
	buff = (char *)malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buff)
		return (NULL);
	temp = ft_gnl_read(temp, fd, buff);
	if (!temp)
		return (NULL);
	lign = ft_extract_new_lign(temp);
	if (!lign || lign[0] == '\0')
	{
		free (lign);
		return (NULL);
	}
	temp = ft_save_new_temp(temp);
	return (lign);
}

// #include <fcntl.h>
// int	main(void)
// {
// 	int fd = open("test.txt", O_RDONLY);
// 	// char *line;

// 	if (fd == -1)
// 		return (1);
// 	// while ((line = get_next_line(fd)) != NULL)
// 	// {
// 	// 	printf("%s", line);
// 	// 	printf("------------------\n");
// 	// 	free(line);
// 	// }
// 	get_next_line(fd);
// 	close(fd);
// 	return (0);
// }
