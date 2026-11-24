/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymaati <ymaati@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 09:55:55 by ymaati            #+#    #+#             */
/*   Updated: 2026/11/24 18:19:48 by ymaati           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*pop_head(t_queue *q)
{
	t_stash	*node;
	char	*line;

	if (!q->head)
		return (NULL);
	node = q->head;
	line = node->str;
	q->head = node->next;
	if (!q->head)
		q->tail = NULL;
	free(node);
	return (line);
}

static char	*extract_line(t_queue *q)
{
	char	*line;
	char	*chunk;
	size_t	i;
	size_t	j;
	int		done;

	line = malloc(line_len(q->head) + 1);
	if (!line)
		return (NULL);
	i = 0;
	done = 0;
	while (q->head && !done)
	{
		done = q->head->has_nl;
		chunk = pop_head(q);
		j = 0;
		while (chunk[j])
			line[i++] = chunk[j++];
		free(chunk);
	}
	line[i] = '\0';
	return (line);
}

static char	process_chunk(t_queue *q, const char *buf, size_t rem, int *found_nl)
{
	size_t	len;

	while (rem > 0)
	{
		len = 0;
		while (len < rem && buf[len] != '\n')
			len++;
		if (len < rem)
		{
			len++;
			*found_nl = 1;
		}
		if (!add_node(q, buf, len))
			return (0);
		buf += len;
		rem -= len;
	}
	return (1);
}

static int	read_until_nl(int fd, t_queue *q)
{
	char	*buf;
	ssize_t	ret;
	int		found_nl;

	buf = malloc((size_t)BUFFER_SIZE + 1);
	if (!buf)
		return (0);
	found_nl = 0;
	ret = 1;
	while (ret > 0 && !found_nl)
	{
		ret = read(fd, buf, BUFFER_SIZE);
		if (ret > 0)
		{
			buf[ret] = '\0';
			if (!process_chunk(q, buf, (size_t)ret, &found_nl))
				ret = -1;
		}
	}
	free(buf);
	return (ret >= 0);
}

char	*get_next_line(int fd)
{
	static t_queue	*list;
	t_queue			*q;
	char			*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	q = get_fd_queue(&list, fd);
	if (!q)
		return (NULL);
	if (q->head && q->head->has_nl)
		return (pop_head(q));
	if (!read_until_nl(fd, q) || !q->head)
		return (remove_fd_queue(&list, q));
	if (q->head->has_nl || !q->head->next)
		return (pop_head(q));
	line = extract_line(q);
	if (!line)
		return (remove_fd_queue(&list, q));
	return (line);
}
