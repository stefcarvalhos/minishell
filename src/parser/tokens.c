/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:25:44 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:25:44 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_tokens(char *input, int *i, int start)
{
	char	quote;

	quote = 0;
	while (input[*i])
	{
		if (!quote && (input[*i] == '\'' || input[*i] == '\"'))
		{
			quote = input[*i];
			(*i)++;
			continue ;
		}
		else if (quote && input[*i] == quote)
		{
			quote = 0;
			(*i)++;
			continue ;
		}
		else if (!quote && (input[*i] == ' ' || input[*i] == '|'
				|| input[*i] == '<' || input[*i] == '>'))
			break ;
		else
			(*i)++;
	}
	return (ft_substr(input, start, *i - start));
}

void	add_token(char *input, int *i, t_token **lst)
{
	char	*op;
	char	*word;
	int		start;

	if ((input[*i] == '<' || input[*i] == '>') && input[*i + 1] == input[*i])
	{
		op = ft_substr(input, *i, 2);
		tokenadd_back(lst, new_token(op, type_token(op)));
		(*i) += 2;
	}
	else if (input[*i] == '|' || input[*i] == '<' || input[*i] == '>')
	{
		op = ft_substr(input, *i, 1);
		tokenadd_back(lst, new_token(op, type_token(op)));
		(*i) += 1;
	}
	else
	{
		start = *i;
		word = get_tokens(input, i, start);
		tokenadd_back(lst, new_token(word, WORD));
	}
}

void	connect_tokens(t_token **tokens, t_token *curr, t_token *new_tokens,
						t_token *next)
{
	t_token	*last_new;
	t_token	*prev;

	last_new = new_tokens;
	while (last_new->next)
		last_new = last_new->next;
	last_new->next = next;
	if (curr == *tokens)
		*tokens = new_tokens;
	else
	{
		prev = *tokens;
		while (prev && prev->next != curr)
			prev = prev->next;
		if (prev)
			prev->next = new_tokens;
	}
	free(curr);
}

static void	process_value(t_token **tokens, t_token *curr,
				t_token *next, t_shell *shell)
{
	char	*expanded;
	char	*original_value;
	int		was_quoted;

	if (curr->type != WORD || !curr->value)
		return ;
	original_value = curr->value;
	was_quoted = check_quoted(original_value);
	expanded = expd_value(original_value, shell);
	free(original_value);
	if (expanded && expanded[0] == '\0' && !was_quoted)
	{
		free(expanded);
		curr->value = NULL;
		return ;
	}
	handle_expansion(tokens, curr, expanded, next);
}

void	expd_tokens(t_token **tokens, t_shell *shell)
{
	t_token	*curr;
	t_token	*next;

	curr = *tokens;
	while (curr)
	{
		next = curr->next;
		process_value(tokens, curr, next, shell);
		curr = next;
	}
}
