/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_io_ops.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:23:38 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:23:38 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	open_target_file(t_io_spec *redir)
{
	int	new_fd;

	if (redir->redir_op == REDIRECT_OUT)
		new_fd = open(redir->pathname, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	else if (redir->redir_op == REDIRECT_APPEND)
		new_fd = open(redir->pathname, O_WRONLY | O_CREAT | O_APPEND, 0644);
	else if (redir->redir_op == REDIRECT_IN)
		new_fd = open(redir->pathname, O_RDONLY);
	else if (redir->redir_op == HERE_DOC)
		new_fd = handle_here_doc(redir);
	else
		return (-1);
	if (new_fd == -1)
	{
		print_error(NULL, redir->pathname, strerror(errno));
		return (-1);
	}
	return (new_fd);
}

int	safe_dup2(int old_fd, int new_fd)
{
	int	fd_result;

	fd_result = dup2(old_fd, new_fd);
	if (fd_result == -1)
	{
		print_error("dup2", NULL, strerror(errno));
		return (-1);
	}
	return (fd_result);
}
