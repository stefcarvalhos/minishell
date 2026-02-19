/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_init.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:22:07 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:22:07 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_env	*env_init(char **envp)
{
	t_env	*env_head;
	t_env	*new_node_ptr;
	int		i;

	env_head = NULL;
	i = 0;
	while (envp[i] != NULL)
	{
		new_node_ptr = new_env_node(envp[i]);
		if (!new_node_ptr)
			return (free_env_list(env_head), NULL);
		env_lstadd_back(&env_head, new_node_ptr);
		i++;
	}
	return (env_head);
}
