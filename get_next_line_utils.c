/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yorimek <yorimek@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 14:14:02 by root              #+#    #+#             */
/*   Updated: 2025/11/19 10:32:10 by yorimek          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	if (!str)
		return (0);
	while (*str)
	{
		i++;
		str++;
	}
	return (i);
}

char	*ft_gnl_dup(char *src)
{
	char	*tab;
	size_t	i;

	i = ft_strlen(src);
	tab = (char *)malloc(sizeof(char) * (i + 1));
	if (!tab)
		return (NULL);
	i = 0;
	while (src[i])
	{
		tab[i] = src[i];
		i++;
	}
	tab[i] = '\0';
	return (tab);
}

char	*ft_gnl_join(char *temp, char *buff)
{
	int		j;
	int		i;
	char	*tab;

	i = 0;
	j = 0;
	if (!buff)
		return (NULL);
	if (!temp)
		return (ft_gnl_dup(buff));
	tab = (char *)malloc(ft_strlen(temp) + ft_strlen(buff) + 1);
	if (!tab)
		return (NULL);
	while (temp[i])
	{
		tab[i] = temp[i];
		i++;
	}
	while (buff[j])
		tab[i++] = buff[j++];
	tab[i] = '\0';
	free(temp);
	return (tab);
}

char	*ft_extract_new_lign(char *temp)
{
	char	*lign;
	int		i;
	int		lign_space;

	if (!temp || !temp[0])
		return (NULL);
	i = 0;
	lign_space = ft_check_new_lign(temp, '\n');
	while (temp[i] && temp[i] != '\n')
		i++;
	lign = (char *)malloc(sizeof(char) * (i + 1 + lign_space));
	if (!lign)
		return (NULL);
	i = 0;
	while (temp[i] && temp[i] != '\n')
	{
		lign[i] = temp [i];
		i++;
	}
	if (lign_space)
		lign[i++] = '\n';
	lign [i] = '\0';
	return (lign);
}

char	*ft_save_new_temp(char *temp)
{
	char	*new_temp;
	int		i;
	int		j;

	i = 0;
	j = 0;
	while (temp[i] && temp[i] != '\n')
		i++;
	if (!temp[i])
	{
		free(temp);
		return (NULL);
	}
	new_temp = (char *)malloc(sizeof(char) * (ft_strlen(temp) - i));
	if (!new_temp)
	{
		free (temp);
		return (NULL);
	}
	i++;
	while (temp[i])
		new_temp[j++] = temp[i++];
	new_temp[j] = '\0';
	free(temp);
	return (new_temp);
}
