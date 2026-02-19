/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_vars_ops.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:22:35 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:22:35 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_env	*find_env_node(t_env *env_list, const char *key)
{
	t_env	*current;

	if (!env_list)
		return (print_error(NULL, NULL, "memory alloc failed"), NULL);
	current = env_list;
	while (current)
	{
		if (current->key && key && ft_strcmp(current->key, key) == 0)
			return (current);
		current = current->next;
	}
	return (NULL);
}

void	update_env_node_value(t_env *node, const char *new_value)
{
	if (!node)
		return ;
	if (node->value)
		free(node->value);
	if (new_value)
	{
		node->value = ft_strdup(new_value);
		if (!node->value)
		{
			print_error(NULL, NULL, "memory alloc failed");
			return ;
		}
	}
	else
		node->value = NULL;
}

int	add_new_env_node(t_env **env_list, const char *key, const char *value)
{
	char	*env_tmp_str;
	char	*final_env_str;
	t_env	*new_node;

	if (value)
	{
		env_tmp_str = ft_strjoin(key, "=");
		if (!env_tmp_str)
			return (1);
		final_env_str = ft_strjoin(env_tmp_str, value);
		if (!final_env_str)
			return (free(env_tmp_str), 1);
		free(env_tmp_str);
	}
	else
	{
		final_env_str = ft_strdup(key);
		if (!final_env_str)
			return (1);
	}
	new_node = new_env_node(final_env_str);
	if (!new_node)
		return (free(final_env_str), 1);
	env_lstadd_back(env_list, new_node);
	return (free(final_env_str), 0);
}

int	set_env_value(t_env **env_list, const char *key, const char *value)
{
	t_env	*found_node;

	if (!env_list || !key)
		return (1);
	found_node = find_env_node(*env_list, key);
	if (found_node)
		return (update_env_node_value(found_node, value), 0);
	else
		return (add_new_env_node(env_list, key, value));
}

char	*get_env_value(const char *key, t_shell *shell)
{
	t_env	*node;

	node = find_env_node(shell->env_list, key);
	if (node && node->value)
		return (node->value);
	return (NULL);
}
