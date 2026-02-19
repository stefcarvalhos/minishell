/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:22:27 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:22:27 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	get_env_list_size(t_env *env_list)
{
	t_env	*current;
	int		i;

	i = 0;
	if (!env_list)
		return (0);
	current = env_list;
	while (current)
	{
		i++;
		current = current->next;
	}
	return (i);
}

char	*create_env_string(char *key, char *value)
{
	char	*str_with_equal;
	char	*str_full;

	if (!key || !value)
		return (NULL);
	str_with_equal = ft_strjoin(key, "=");
	if (!str_with_equal)
		return (NULL);
	str_full = ft_strjoin(str_with_equal, value);
	if (!str_full)
		return (NULL);
	free(str_with_equal);
	return (str_full);
}

char	**env_to_char_array(t_env *env_list)
{
	char	**env_arr;
	t_env	*current;
	int		i;

	env_arr = malloc((get_env_list_size(env_list) + 1) * sizeof(char *));
	current = env_list;
	i = 0;
	while (current)
	{
		if (current->value)
			env_arr[i] = create_env_string(current->key, current->value);
		else
			env_arr[i] = ft_strdup(current->key);
		if (!env_arr[i])
			return (ft_free_char_array(env_arr), NULL);
		i++;
		current = current->next;
	}
	env_arr[i] = NULL;
	return (env_arr);
}

int	export_env_value(t_env **env_list, const char *key,
						const char *value, int has_equal)
{
	t_env	*found_node;

	if (!env_list || !key)
		return (1);
	found_node = find_env_node(*env_list, key);
	if (found_node)
	{
		if (has_equal && value)
			update_env_node_value(found_node, value);
		return (0);
	}
	else
		return (add_new_env_node(env_list, key, value));
}
