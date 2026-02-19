/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:23:02 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:23:02 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	ft_is_delimiter_match(const char *line, const char *delim)
{
	if (ft_strcmp(line, delim) == 0)
		return (1);
	return (0);
}

static int	ft_write_line_to_fd(int temp_fd, char *line)
{
	size_t	len;

	len = ft_strlen(line);
	if (write(temp_fd, line, len) != (ssize_t)len)
	{
		free(line);
		return (1);
	}
	if (write(temp_fd, "\n", 1) != 1)
	{
		free(line);
		return (1);
	}
	free(line);
	return (0);
}

static int	ft_read_input_loop(int temp_fd, const char *delim)
{
	char	*line;

	while (1)
	{
		line = readline("> ");
		if (line == NULL)
			break ;
		if (ft_is_delimiter_match(line, delim))
		{
			free(line);
			break ;
		}
		if (ft_write_line_to_fd(temp_fd, line) != 0)
			return (1);
	}
	return (0);
}

int	handle_here_doc(t_io_spec *redir)
{
	int	write_fd;
	int	read_fd;

	write_fd = open(HD_TEMP_NAME, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (write_fd == -1)
	{
		print_error("here_doc", HD_TEMP_NAME, strerror(errno));
		return (-1);
	}
	if (ft_read_input_loop(write_fd, redir->pathname) != 0)
	{
		close(write_fd);
		unlink(HD_TEMP_NAME);
		return (-1);
	}
	close(write_fd);
	read_fd = open(HD_TEMP_NAME, O_RDONLY);
	if (read_fd == -1)
	{
		print_error("here_doc", HD_TEMP_NAME, strerror(errno));
		return (-1);
	}
	if (unlink(HD_TEMP_NAME) == -1)
		return (close(read_fd), -1);
	return (read_fd);
}
