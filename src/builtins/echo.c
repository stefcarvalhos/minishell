/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:19:13 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:19:13 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	ft_check_flags(char **args, int *no_newline_flag_out)
{
	int	i;
	int	j;

	i = 1;
	*no_newline_flag_out = 0;
	while (args[i] && args[i][0] == '-')
	{
		j = 1;
		while (args[i][j] == 'n')
			j++;
		if (args[i][j] == '\0' && j > 1)
		{
			*no_newline_flag_out = 1;
			i++;
		}
		else
			break ;
	}
	return (i);
}

int	ft_echo(char **args, t_shell *shell)
{
	int	i;
	int	no_newline_flag;

	(void)shell;
	i = ft_check_flags(args, &no_newline_flag);
	while (args[i])
	{
		ft_putstr_fd(args[i], STDOUT_FILENO);
		if (args[i + 1])
			ft_putstr_fd(" ", STDOUT_FILENO);
		i++;
	}
	if (no_newline_flag == 0)
		ft_putstr_fd("\n", STDOUT_FILENO);
	return (0);
}
