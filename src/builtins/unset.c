/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:20:15 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:20:15 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_is_valid_varname(char *cmd, char *arg)
{
	int	i;

	i = 0;
	if (arg[0] == '\0')
		return (print_error(cmd, arg, "not a valid identifier"), 1);
	if (ft_isalpha(arg[i]) || arg[i] == '_')
		i++;
	else
		return (print_error(cmd, arg, "not a valid identifier"), 1);
	while (arg[i])
	{
		if (ft_isalnum(arg[i]) || arg[i] == '_')
			i++;
		else
			return (print_error(cmd, arg, "not a valid identifier"), 1);
	}
	return (0);
}

static int	ft_remove_env_node(char *arg_to_unset, t_shell *shell)
{
	t_env	*prev_node;
	t_env	*curr_node;

	if (!shell || !shell->env_list)
		return (0);
	if (ft_strcmp(shell->env_list->key, arg_to_unset) == 0)
	{
		curr_node = shell->env_list;
		shell->env_list = curr_node->next;
		free(curr_node->key);
		return (free(curr_node->value), free(curr_node), 0);
	}
	prev_node = shell->env_list;
	curr_node = shell->env_list->next;
	while (curr_node && ft_strcmp(curr_node->key, arg_to_unset) != 0)
	{
		prev_node = curr_node;
		curr_node = curr_node->next;
	}
	if (curr_node)
		return (prev_node->next = curr_node->next, free(curr_node->key),
			free(curr_node->value), free(curr_node), 0);
	return (0);
}

int	ft_unset(char **args, t_shell *shell)
{
	int	final_exit_status;

	final_exit_status = 0;
	args++;
	if (!*args)
		return (final_exit_status);
	while (*args)
	{
		if (ft_is_valid_varname("unset", *args) != 0)
			final_exit_status = 1;
		else
			ft_remove_env_node(*args, shell);
		args++;
	}
	return (final_exit_status);
}
