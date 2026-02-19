/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens_lst.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:25:24 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:25:24 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_token	*new_token(char *token, t_token_type type)
{
	t_token	*new;

	new = malloc(sizeof(t_token));
	if (!new)
		return (NULL);
	new->value = token;
	new->type = type;
	new->next = NULL;
	return (new);
}

void	tokenadd_back(t_token **lst, t_token *new)
{
	t_token	*last;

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

void	free_tokenlst(t_token *lst)
{
	t_token	*tmp;

	while (lst)
	{
		tmp = lst->next;
		free(lst->value);
		free(lst);
		lst = tmp;
	}
}

t_token_type	type_token(char *token)
{
	if (!ft_strcmp(token, "|"))
		return (PIPE);
	if (!ft_strcmp(token, "<"))
		return (REDIRECT_IN);
	if (!ft_strcmp(token, "<<"))
		return (HERE_DOC);
	if (!ft_strcmp(token, ">"))
		return (REDIRECT_OUT);
	if (!ft_strcmp(token, ">>"))
		return (REDIRECT_APPEND);
	return (WORD);
}

t_token	*break_token(char *input)
{
	int		i;
	t_token	*lst;

	lst = NULL;
	i = 0;
	while (input[i])
	{
		while (input[i] && input[i] == ' ')
			i++;
		if (!input[i])
			break ;
		add_token(input, &i, &lst);
	}
	return (lst);
}
