/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:23:32 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:23:32 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	child_configure(t_cmd *cmd, t_shell *shell, int pipe_in, int pipe_out)
{
	if (configure_signals_for_child() != 0)
	{
		free_close(shell, shell->cmds_head);
		exit(EXIT_FAILURE);
	}
	if (redirect_child_pipe(pipe_in, pipe_out) != 0)
	{
		free_close(shell, shell->cmds_head);
		exit(EXIT_FAILURE);
	}
	close_unused_fds();
	if (cmd->redirections && setup_redirections(cmd, shell) != 0)
	{
		free_close(shell, shell->cmds_head);
		exit(EXIT_FAILURE);
	}
}

static void	child_routine_ext(t_cmd *cmd, t_shell *shell, char *pathname,
								char **env_arr)
{
	if (!env_arr)
	{
		free(pathname);
		perror("minishell: Malloc failure");
		free_close(shell, shell->cmds_head);
		exit(EXIT_FAILURE);
	}
	execve(pathname, cmd->args, env_arr);
	free(pathname);
	ft_free_char_array(env_arr);
	perror(cmd->args[0]);
	free_close(shell, shell->cmds_head);
	exit(126);
}

void	child_routine(t_cmd *cmd, t_shell *shell, int pipe_in, int pipe_out)
{
	char	*pathname;
	char	**env_arr;
	int		status;

	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	child_configure(cmd, shell, pipe_in, pipe_out);
	if (!cmd->args || !cmd->args[0])
	{
		free_close(shell, shell->cmds_head);
		exit(0);
	}
	if (is_builtin(cmd->args[0]))
	{
		status = execute_builtin(cmd->args, shell);
		free_close(shell, shell->cmds_head);
		exit(status);
	}
	pathname = find_executable(cmd->args[0], shell);
	if (!pathname)
		handle_execution_error(cmd->args[0], shell, shell->cmds_head);
	env_arr = env_to_char_array(shell->env_list);
	child_routine_ext(cmd, shell, pathname, env_arr);
}

int	redirect_child_pipe(int p_in, int p_out)
{
	if (p_in != -1)
	{
		if (safe_dup2(p_in, STDIN_FILENO) == -1)
			return (1);
		close(p_in);
	}
	if (p_out != -1)
	{
		if (safe_dup2(p_out, STDOUT_FILENO) == -1)
			return (1);
		close(p_out);
	}
	return (0);
}
