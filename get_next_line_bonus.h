/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idaitihy <idaitihy@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 16:01:49 by idaitihy          #+#    #+#             */
/*   Updated: 2026/12/12 15:18:12 by idaitihy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# ifndef FD_MAX
#  define FD_MAX 1048576
# endif

char	*ft_free(char *s1, char *s2);
char	*ft_read(int fd, char *str);
char	*ft_line(char *str);
char	*ft_clean(char *str);
char	*get_next_line(int fd);
size_t	ft_strlen(char *str);
int		ft_strchr(char *str);
char	*ft_strjoin(char *s1, char *s2);

#endif