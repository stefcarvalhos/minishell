/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirect_setup.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:23:46 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:23:46 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	handle_single_redir(t_io_spec *redir, t_shell *shell)
{
	int	fd;
	int	dup_status;

	(void)shell;
	fd = open_target_file(redir);
	if (fd == -1)
		return (1);
	dup_status = safe_dup2(fd, redir->fd_target);
	close (fd);
	if (dup_status == -1)
		return (1);
	return (0);
}

int	setup_redirections(t_cmd *cmd, t_shell *shell)
{
	t_io_spec	*current;
	int			exit_status;

	current = cmd->redirections;
	exit_status = 0;
	while (current)
	{
		exit_status = handle_single_redir(current, shell);
		if (exit_status != 0)
			return (exit_status);
		current = current->next;
	}
	return (0);
}

int	only_redir(t_cmd *cmds, t_shell *shell)
{
	int	saved_stdin;
	int	saved_stdout;
	int	redir_status;

	saved_stdin = dup(STDIN_FILENO);
	saved_stdout = dup(STDOUT_FILENO);
	if (saved_stdin == -1 || saved_stdout == -1)
	{
		safe_close_fd(saved_stdin);
		safe_close_fd(saved_stdout);
		return (EXIT_FAILURE);
	}
	redir_status = setup_redirections(cmds, shell);
	safe_dup2(saved_stdin, STDIN_FILENO);
	safe_dup2(saved_stdout, STDOUT_FILENO);
	safe_close_fd(saved_stdin);
	safe_close_fd(saved_stdout);
	if (redir_status != 0)
	{
		shell->last_exit_status = redir_status;
		return (redir_status);
	}
	shell->last_exit_status = 0;
	return (0);
}
