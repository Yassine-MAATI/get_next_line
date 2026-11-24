/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymaati <ymaati@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 10:13:47 by ymaati            #+#    #+#             */
/*   Updated: 2026/11/24 12:48:38 by ymaati           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# include <stdlib.h>
# include <unistd.h>

typedef struct s_stash
{
	int				has_nl;
	size_t			len;
	char			*str;
	struct s_stash	*next;
}	t_stash;

typedef struct s_queue
{
	int				fd;
	t_stash			*head;
	t_stash			*tail;
	struct s_queue	*next;
}	t_queue;

t_queue	*get_fd_queue(t_queue **list, int fd);
char	*remove_fd_queue(t_queue **list, t_queue *target);
char	*get_next_line(int fd);
char	*ft_strndup(const char *str, size_t len);
int		add_node(t_queue *q, const char *s, size_t len);
size_t	line_len(t_stash *node);

#endif
