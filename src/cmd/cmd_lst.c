/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_lst.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:20:25 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:20:25 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_cmd	*new_cmd(void)
{
	t_cmd	*cmd;

	cmd = malloc(sizeof(t_cmd));
	if (!cmd)
		return (NULL);
	cmd->args = NULL;
	cmd->redirections = NULL;
	cmd->next = NULL;
	return (cmd);
}

void	cmdadd_back(t_cmd **lst, t_cmd *new)
{
	t_cmd	*last;

	if (!lst || !new)
		return ;
	if (*lst == NULL)
	{
		*lst = new;
		return ;
	}
	last = *lst;
	while (last->next != NULL)
		last = last->next;
	last->next = new;
}

void	free_cmdlst(t_cmd *lst)
{
	t_cmd	*tmp;
	int		i;

	while (lst)
	{
		tmp = lst->next;
		if (lst->args)
		{
			i = 0;
			while (lst->args[i])
				free(lst->args[i++]);
			free(lst->args);
		}
		if (lst->redirections)
			free_io_spec_list(lst->redirections);
		free(lst);
		lst = tmp;
	}
}
