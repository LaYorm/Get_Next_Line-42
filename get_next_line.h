/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yorimek <yorimek@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 14:13:47 by root              #+#    #+#             */
/*   Updated: 2025/11/19 10:00:21 by yorimek          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 5
# endif

// Includes

# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>

// Prototypes fcts

char		*get_next_line(int fd);
char		*ft_gnl_dup(char *src);
int			ft_strlen(char *str);
char		*ft_gnl_join(char *lign, char *temp);
int			ft_check_new_lign(char *temp, char c);
char		*ft_extract_new_lign(char *temp);
char		*ft_save_new_temp(char *temp);

#endif