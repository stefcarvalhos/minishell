/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   io_spec_lst.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:21:55 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:21:55 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_io_spec	*new_io_spec(int fd_target, t_token_type op, char *pathname)
{
	t_io_spec	*new_spec;

	new_spec = malloc(sizeof(t_io_spec));
	if (!new_spec)
		return (NULL);
	new_spec->fd_target = fd_target;
	new_spec->redir_op = op;
	new_spec->pathname = ft_strdup(pathname);
	if (!new_spec->pathname)
	{
		free(new_spec);
		return (NULL);
	}
	new_spec->next = NULL;
	return (new_spec);
}

void	io_spec_add_back(t_io_spec **lst, t_io_spec *new)
{
	t_io_spec	*current;

	if (!lst || !new)
		return ;
	if (*lst == NULL)
	{
		*lst = new;
		return ;
	}
	current = *lst;
	while (current->next != NULL)
		current = current->next;
	current->next = new;
}

void	free_io_spec_list(t_io_spec *lst)
{
	t_io_spec	*tmp;

	while (lst)
	{
		tmp = lst->next;
		if (lst->pathname)
			free(lst->pathname);
		free(lst);
		lst = tmp;
	}
}
