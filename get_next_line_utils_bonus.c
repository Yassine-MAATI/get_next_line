/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymaati <ymaati@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 10:43:04 by ymaati            #+#    #+#             */
/*   Updated: 2026/11/24 12:44:24 by ymaati           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

t_queue	*get_fd_queue(t_queue **list, int fd)
{
	t_queue	*cur;

	cur = *list;
	while (cur)
	{
		if (cur->fd == fd)
			return (cur);
		cur = cur->next;
	}
	cur = malloc (sizeof(t_queue));
	if (!cur)
		return (NULL);
	cur->fd = fd;
	cur->head = NULL;
	cur->tail = NULL;
	cur->next = *list;
	*list = cur;
	return (cur);
}

char	*remove_fd_queue(t_queue **list, t_queue *target)
{
	t_stash	*temp;

	while (*list && *list != target)
		list = &(*list)->next;
	if (*list == target)
		*list = target->next;
	while (target->head)
	{
		temp = target->head->next;
		free (target->head->str);
		free (target->head);
		target->head = temp;
	}
	free (target);
	return (NULL);
}

char	*ft_strndup(const char *s, size_t len)
{
	char	*ret;
	size_t	i;

	ret = malloc (len + 1);
	if (!ret)
		return (NULL);
	i = 0;
	while (i < len)
	{
		ret[i] = s[i];
		i++;
	}
	ret[i] = '\0';
	return (ret);
}

int	add_node(t_queue *q, const char *s, size_t len)
{
	t_stash	*node;

	node = malloc(sizeof(t_stash));
	if (!node)
		return (0);
	node->str = ft_strndup(s, len);
	if (!node->str)
	{
		free(node);
		return (0);
	}
	node->len = len;
	node->has_nl = (s[len - 1] == '\n');
	node->next = NULL;
	if (q->tail)
		q->tail->next = node;
	else
		q->head = node;
	q->tail = node;
	return (1);
}

size_t	line_len(t_stash *node)
{
	size_t	total;

	total = 0;
	while (node)
	{
		total += node->len;
		if (node->has_nl)
			break ;
		node = node->next;
	}
	return (total);
}
