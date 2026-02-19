/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:20:09 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:20:09 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_pwd(t_shell *shell)
{
	if (!shell || !shell->cwd)
	{
		print_error("pwd", NULL, "Current directory not available.");
		return (1);
	}
	ft_putendl_fd(shell->cwd, STDOUT_FILENO);
	return (0);
}
