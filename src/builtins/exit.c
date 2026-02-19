/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:19:29 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:19:29 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_numeric(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '-' || str[i] == '+')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}

static int	check_overflow(long long num, int digit, int sign)
{
	if (sign == 1)
	{
		if (num > LLONG_MAX / 10)
			return (1);
		if (num == LLONG_MAX / 10 && digit > 7)
			return (1);
	}
	else
	{
		if (num > -(LLONG_MIN / 10))
			return (1);
		if (num == -(LLONG_MIN / 10) && digit > 8)
			return (1);
	}
	return (0);
}

static int	parse_extreme_num(const char *str, long long *result)
{
	int			i;
	int			sig;
	long long	num;

	i = 0;
	sig = 1;
	num = 0;
	while (str[i] == 32 || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sig = -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		if (check_overflow(num, str[i] - '0', sig))
			return (0);
		num = num * 10 + (str[i] - '0');
		i++;
	}
	*result = num * sig;
	return (1);
}

int	ft_exit(char **args, t_shell *shell)
{
	long long	exit_val;

	ft_putendl_fd("exit", STDOUT_FILENO);
	if (!args[1])
		return (shell->last_exit_status);
	if (!is_numeric(args[1]))
	{
		print_error("exit", args[1], "numeric argument required");
		return (2);
	}
	if (args[2])
	{
		print_error("exit", NULL, "too many arguments");
		return (1);
	}
	if (!parse_extreme_num(args[1], &exit_val))
	{
		print_error("exit", args[1], "numeric argument required");
		return (2);
	}
	return ((int)(exit_val % 256));
}

void	exec_exit(t_cmd *cmd, t_shell *shell, int stdin_fd, int stdout_fd)
{
	if (ft_strcmp(cmd->args[0], "exit") == 0)
	{
		if (count_args(cmd->args) <= 2)
		{
			free_close(shell, cmd);
			restore_close_fds(stdin_fd, stdout_fd);
			exit(shell->last_exit_status);
		}
		else if (!is_numeric(cmd->args[1]))
		{
			free_close(shell, cmd);
			restore_close_fds(stdin_fd, stdout_fd);
			exit(shell->last_exit_status);
		}
	}
}
