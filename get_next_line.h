/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymaati <ymaati@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 10:13:47 by ymaati            #+#    #+#             */
/*   Updated: 2026/11/24 12:06:05 by ymaati           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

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
	t_stash	*head;
	t_stash	*tail;
}	t_queue;

char	*get_next_line(int fd);
ssize_t	check_nl(const char *s);
char	*ft_strndup(const char *str, size_t len);
void	clear_stash(t_queue *q);
int		add_node(t_queue *q, const char *s, size_t len);
size_t	line_len(t_stash *node);

#endif
