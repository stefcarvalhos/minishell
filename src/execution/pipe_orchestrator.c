/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe_orchestrator.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:23:14 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:23:14 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	wait_error(int *i, int count, pid_t *pids, int *last_exit)
{
	int	status;

	if (errno == EINTR && g_received_signal != 0)
	{
		*last_exit = 130;
		g_received_signal = 0;
		(*i)++;
		while (*i < count)
		{
			waitpid(pids[*i], &status, 0);
			(*i)++;
		}
		return (1);
	}
	else if (errno == EINTR)
		return (2);
	else
	{
		perror("minishell: waitpid error");
		*last_exit = EXIT_FAILURE;
		return (1);
	}
}

static int	configure_pipe(int new_pipe[2], t_cmd *cmd, int *pipe_out,
							int *next_in)
{
	*pipe_out = -1;
	*next_in = -1;
	if (cmd->next != NULL)
	{
		if (safe_pipe(new_pipe) == -1)
			return (-1);
		*pipe_out = new_pipe[1];
		*next_in = new_pipe[0];
	}
	return (0);
}

static int	exec_single(t_cmd *cmd, t_shell *shell,
							int *pipe_in, pid_t *pid)
{
	int	new_pipe[2];
	int	pipe_out;
	int	next_in;

	if (configure_pipe(new_pipe, cmd, &pipe_out, &next_in) == -1)
		return (-1);
	*pid = create_child_process_pipe(cmd, shell, *pipe_in, pipe_out);
	if (*pid == -1)
	{
		safe_close_fd(pipe_out);
		safe_close_fd(next_in);
		return (-1);
	}
	pipe_close_fds(pipe_in, pipe_out, next_in);
	return (0);
}

static int	aux_exec_pipe(t_cmd *cmd, t_shell *shell, pid_t *pids, int pipe_in)
{
	int		i;

	i = 0;
	while (cmd != NULL)
	{
		if (exec_single(cmd, shell, &pipe_in, &pids[i]) == -1)
		{
			safe_close_fd(pipe_in);
			while (--i >= 0)
				kill(pids[i], SIGKILL);
			shell->pids = NULL;
			shell->cmds_head = NULL;
			free(pids);
			return (EXIT_FAILURE);
		}
		i++;
		cmd = cmd->next;
	}
	return (0);
}

int	exec_pipe(t_cmd *cmds, t_shell *shell)
{
	pid_t	*pids;
	t_cmd	*cmd;
	int		pipe_in;
	int		count;
	int		status;

	pipe_in = -1;
	pids = alloc_pids(cmds, &count);
	if (!pids)
		return (EXIT_FAILURE);
	shell->pids = pids;
	shell->cmds_head = cmds;
	cmd = cmds;
	if (cmd != NULL)
		aux_exec_pipe(cmd, shell, pids, -1);
	safe_close_fd(pipe_in);
	status = wait_pipes(pids, count, shell);
	shell->pids = NULL;
	shell->cmds_head = NULL;
	free(pids);
	return (status);
}
