/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:22:50 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:22:50 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_free_char_array(char **arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

void	handle_execution_error(char *command, t_shell *shell, t_cmd *cmds)
{
	if (ft_strchr(command, '/'))
	{
		if (access(command, F_OK) != 0)
		{
			print_error(command, NULL, "No such file or directory");
			free_close(shell, cmds);
			exit(127);
		}
		else
		{
			print_error(command, NULL, "Permission denied");
			free_close(shell, cmds);
			exit(126);
		}
	}
	else
	{
		print_error(command, NULL, "command not found");
		free_close(shell, cmds);
		exit(127);
	}
}

int	is_builtin(char *cmd)
{
	if (ft_strcmp(cmd, "cd") == 0)
		return (1);
	else if (ft_strcmp(cmd, "echo") == 0)
		return (1);
	else if (ft_strcmp(cmd, "env") == 0)
		return (1);
	else if (ft_strcmp(cmd, "exit") == 0)
		return (1);
	else if (ft_strcmp(cmd, "export") == 0)
		return (1);
	else if (ft_strcmp(cmd, "pwd") == 0)
		return (1);
	else if (ft_strcmp(cmd, "unset") == 0)
		return (1);
	else
		return (0);
}

int	execute_builtin(char **args, t_shell *shell)
{
	if (ft_strcmp(args[0], "cd") == 0)
		return (ft_cd(args, shell));
	else if (ft_strcmp(args[0], "echo") == 0)
		return (ft_echo(args, shell));
	else if (ft_strcmp(args[0], "env") == 0)
	{
		if (args[1])
		{
			print_error(args[0], args[1], "No such file or directory");
			return (127);
		}
		else
			return (ft_env(shell));
	}
	else if (ft_strcmp(args[0], "exit") == 0)
		return (ft_exit(args, shell));
	else if (ft_strcmp(args[0], "export") == 0)
		return (ft_export(args, shell));
	else if (ft_strcmp(args[0], "pwd") == 0)
		return (ft_pwd(shell));
	else if (ft_strcmp(args[0], "unset") == 0)
		return (ft_unset(args, shell));
	else
		return (1);
}

void	free_close(t_shell *shell, t_cmd *cmds)
{
	if (shell->pids)
		free(shell->pids);
	if (shell->cwd)
		free(shell->cwd);
	if (cmds)
		free_cmdlst(cmds);
	if (shell->env_list)
		free_env_list(shell->env_list);
	if (shell->stdin_backup > 0)
		close(shell->stdin_backup);
	if (shell->stdout_backup > 0)
		close(shell->stdout_backup);
	rl_clear_history();
}
