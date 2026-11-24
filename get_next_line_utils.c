/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymaati <ymaati@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 10:43:04 by ymaati            #+#    #+#             */
/*   Updated: 2026/11/20 12:08:32 by ymaati           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

ssize_t	check_nl(const char *s)
{
	const char	*p;

	if (!s)
		return (-1);
	p = s;
	while (*p)
	{
		if (*p == '\n')
			return (p - s);
		p++;
	}
	return (-1);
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

void	clear_stash(t_queue *q)
{
	t_stash	*tmp;

	while (q->head)
	{
		tmp = q->head->next;
		free(q->head->str);
		free(q->head);
		q->head = tmp;
	}
	q->tail = NULL;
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
