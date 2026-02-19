/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 19:28:45 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/13 22:31:05 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	count_len(const char *value, t_env *env_list, int last_exit)
{
	int	i;
	int	len;

	i = 0;
	len = 0;
	while (value[i])
	{
		if (value[i] == '$')
			len += process_dollarlen(value, &i, env_list, last_exit);
		else if (value[i] == '~')
			len += process_tildelen(value, &i, env_list);
		else
		{
			len++;
			i++;
		}
	}
	return (len);
}

static void	force_all_word_type(t_token *tokens)
{
	t_token	*tmp;

	tmp = tokens;
	while (tmp)
	{
		tmp->type = WORD;
		tmp = tmp->next;
	}
}

void	handle_expansion(t_token **tokens, t_token *curr,
				char *expanded, t_token *next)
{
	t_token	*new_tokens;

	if (!ft_strchr(expanded, ' '))
	{
		curr->value = expanded;
		return ;
	}
	new_tokens = break_token(expanded);
	free(expanded);
	force_all_word_type(new_tokens);
	connect_tokens(tokens, curr, new_tokens, next);
}
