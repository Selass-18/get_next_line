/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idaitihy <idaitihy@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 11:34:37 by idaitihy          #+#    #+#             */
/*   Updated: 2026/12/08 11:35:25 by idaitihy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# include <stdlib.h>
# include <unistd.h>

char	*get_next_line(int fd);
char	*ft_read(int fd, char *str);
char	*ft_line(char *str);
char	*ft_clean(char *str);
char	*ft_strjoin(char *s1, char *s2);
char	*ft_free(char *s1, char *s2);
int		ft_strchr(char *str);
size_t	ft_strlen(char *str);

#endif
