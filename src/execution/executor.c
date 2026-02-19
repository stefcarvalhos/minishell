/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:22:58 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:22:58 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	execute_single_command(t_cmd *cmd, t_shell *shell)
{
	pid_t	pid;
	int		status;
	int		exit_status;

	shell->cmds_head = cmd;
	pid = create_child_process_pipe(cmd, shell, -1, -1);
	if (pid == -1)
		return (shell->cmds_head = NULL, EXIT_FAILURE);
	if (waitpid(pid, &status, 0) == -1)
	{
		if (errno == EINTR && g_received_signal != 0)
		{
			shell->last_exit_status = 130;
			return (shell->cmds_head = NULL, shell->last_exit_status);
		}
		perror("minishell: waitpid failed");
		return (shell->cmds_head = NULL, EXIT_FAILURE);
	}
	exit_status = determine_exit_status(status);
	shell->last_exit_status = exit_status;
	return (shell->cmds_head = NULL, exit_status);
}

int	restore_close_fds(int stdin_fd, int stdout_fd)
{
	if (stdin_fd != -1 && safe_dup2(stdin_fd, STDIN_FILENO) == -1)
		return (close(stdin_fd), close(stdout_fd), EXIT_FAILURE);
	if (stdout_fd != -1 && safe_dup2(stdout_fd, STDOUT_FILENO) == -1)
		return (close(stdin_fd), close(stdout_fd), EXIT_FAILURE);
	if (stdin_fd != -1)
		close(stdin_fd);
	if (stdout_fd != -1)
		close(stdout_fd);
	return (0);
}

int	count_args(char **args)
{
	int		len;

	len = 0;
	while (args[len])
		len++;
	return (len);
}

int	exec_builtin(t_cmd *cmd, t_shell *shell)
{
	int	stdin_fd;
	int	stdout_fd;
	int	redir_status;

	stdin_fd = dup(STDIN_FILENO);
	stdout_fd = dup(STDOUT_FILENO);
	if (stdin_fd == -1 || stdout_fd == -1)
		return (safe_close_fd(stdin_fd), safe_close_fd(stdout_fd),
			EXIT_FAILURE);
	if (cmd->redirections)
	{
		redir_status = setup_redirections(cmd, shell);
		if (redir_status != 0)
			return (restore_close_fds(stdin_fd, stdout_fd), redir_status);
	}
	shell->last_exit_status = execute_builtin(cmd->args, shell);
	exec_exit(cmd, shell, stdin_fd, stdout_fd);
	restore_close_fds(stdin_fd, stdout_fd);
	return (shell->last_exit_status);
}

int	execute_commands(t_cmd *cmds, t_shell *shell)
{
	int	status;

	if (!cmds)
		return (shell->last_exit_status);
	if (!cmds->args && cmds->redirections && !cmds->next)
		return (only_redir(cmds, shell));
	if (!cmds->args)
		return (shell->last_exit_status);
	if (!cmds->next && is_builtin(cmds->args[0]))
		return (exec_builtin(cmds, shell));
	shell->in_execution = 1;
	if (set_handler_exec() != 0)
		return (EXIT_FAILURE);
	if (cmds->next)
		status = exec_pipe(cmds, shell);
	else
		status = execute_single_command(cmds, shell);
	shell->last_exit_status = status;
	shell->in_execution = 0;
	if (set_handler_interact() != 0)
		return (EXIT_FAILURE);
	return (shell->last_exit_status);
}
