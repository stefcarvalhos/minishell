/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:23:27 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:23:27 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	safe_pipe(int *pipefd)
{
	if (pipe(pipefd) == -1)
	{
		perror("minishell: pipe error");
		return (-1);
	}
	return (0);
}

void	safe_close_fd(int fd)
{
	if (fd != -1 && fd > STDERR_FILENO)
	{
		close(fd);
	}
}

void	close_unused_fds(void)
{
	int	fd;
	int	max_fd;

	max_fd = 1024;
	fd = 3;
	while (fd < max_fd)
	{
		close(fd);
		fd++;
	}
}

int	determine_exit_status(int status)
{
	int	exit_status;

	if (WIFEXITED(status))
	{
		exit_status = WEXITSTATUS(status);
	}
	else if (WIFSIGNALED(status))
	{
		exit_status = 128 + WTERMSIG(status);
		if (WTERMSIG(status) == SIGQUIT)
		{
			ft_putstr_fd("Quit (core dumped)\n", STDERR_FILENO);
		}
	}
	else
	{
		exit_status = EXIT_FAILURE;
	}
	return (exit_status);
}

pid_t	*alloc_pids(t_cmd *cmds, int *count_out)
{
	int		count;
	t_cmd	*current;
	pid_t	*pids;

	count = 0;
	current = cmds;
	while (current != NULL)
	{
		count++;
		current = current->next;
	}
	*count_out = count;
	if (count == 0)
		return (NULL);
	pids = (pid_t *)malloc(sizeof(pid_t) * count);
	if (!pids)
		return (NULL);
	return (pids);
}
