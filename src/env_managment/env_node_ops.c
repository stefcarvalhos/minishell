/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_node_ops.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:22:13 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:22:13 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_env	*new_env_node(const char *env_curr_str)
{
	t_env	*new_node;
	char	*key;
	char	*value;

	new_node = malloc(sizeof(t_env));
	if (!new_node)
		return (NULL);
	if (!env_extract(env_curr_str, &key, &value))
		return (free(new_node), NULL);
	new_node->key = key;
	new_node->value = value;
	new_node->next = NULL;
	return (new_node);
}

void	env_lstadd_back(t_env **lst, t_env *new_node)
{
	t_env	*current;

	if (!lst || !new_node)
		return ;
	if (*lst == NULL)
	{
		*lst = new_node;
		return ;
	}
	current = *lst;
	while (current->next != NULL)
		current = current->next;
	current->next = new_node;
}

void	free_env_list(t_env *head)
{
	t_env	*current;
	t_env	*next_node;

	if (!head)
		return ;
	current = head;
	while (current)
	{
		next_node = current->next;
		if (current->key)
			free(current->key);
		if (current->value)
			free(current->value);
		free(current);
		current = next_node;
	}
}
