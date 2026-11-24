/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymaati <ymaati@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 09:55:55 by ymaati            #+#    #+#             */
/*   Updated: 2026/11/24 18:18:17 by ymaati           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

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

static char	process_chunks(t_queue *q, const char *buf, size_t rem, int *found_nl)
{
	ssize_t	nl;
	size_t	len;

	while (rem > 0)
	{
		nl = check_nl(buf);
		if (nl >= 0)
		{
			len = (size_t)nl + 1;
			*found_nl = 1;
		}
		else
			len = rem;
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
			if (!process_chunks(q, buf, (size_t)ret, &found_nl))
				ret = -1;
		}
	}
	free(buf);
	return (ret >= 0);
}

char	*get_next_line(int fd)
{
	static t_queue	q;
	char			*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (q.head && q.head->has_nl)
		return (pop_head(&q));
	if (!read_until_nl(fd, &q))
	{
		clear_stash(&q);
		return (NULL);
	}
	if (!q.head)
		return (NULL);
	if (q.head->has_nl || !q.head->next)
		return (pop_head(&q));
	line = extract_line(&q);
	if (!line)
		clear_stash(&q);
	return (line);
}
