/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe_parent_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:23:19 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:23:19 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

pid_t	create_child_process_pipe(t_cmd *cmd, t_shell *shell,
								int pipe_in, int pipe_out)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
	{
		perror("minishell: Fork failure");
		return (-1);
	}
	if (pid == 0)
	{
		child_routine(cmd, shell, pipe_in, pipe_out);
		free_close(shell, shell->cmds_head);
		exit(EXIT_FAILURE);
	}
	return (pid);
}

void	pipe_close_fds(int *in_ptr, int out_fd, int next_in)
{
	if (*in_ptr != -1)
		safe_close_fd(*in_ptr);
	if (out_fd != -1)
		safe_close_fd(out_fd);
	*in_ptr = next_in;
}

int	wait_pipes(pid_t *pids, int count, t_shell *shell)
{
	int		i;
	int		status;
	int		last_exit;
	pid_t	pid;

	i = 0;
	last_exit = 0;
	while (i < count)
	{
		pid = waitpid(pids[i], &status, 0);
		if (pid == -1)
		{
			if (wait_error(&i, count, pids, &last_exit) == 1)
				return (last_exit);
			if (wait_error(&i, count, pids, &last_exit) == 2)
				continue ;
		}
		if (WIFEXITED(status))
			last_exit = WEXITSTATUS(status);
		else if (WIFSIGNALED(status))
			last_exit = WTERMSIG(status) + 128;
		i++;
	}
	shell->last_exit_status = last_exit;
	return (last_exit);
}
