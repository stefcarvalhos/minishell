/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pre_parser.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:25:10 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:25:10 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	check_quotes(const char *input)
{
	int		i;
	char	quote;

	i = 0;
	quote = 0;
	while (input[i])
	{
		if (!quote && (input[i] == '\'' || input[i] == '\"'))
			quote = input[i];
		else if (quote && input[i] == quote)
			quote = 0;
		i++;
	}
	if (quote)
		return (printf("error: unclosed quote\n"), 1);
	return (0);
}

int	check_pipes(t_token *tokens)
{
	if (tokens && tokens->type == PIPE)
		return (printf("error: unexpected token '|'\n"), 1);
	while (tokens)
	{
		if (tokens->type == PIPE)
		{
			if (!tokens->next)
				return (printf("error: unexpected token 'newline'\n"), 1);
			if (tokens->next->type == PIPE)
				return (printf("error: unexpected token '||'\n"), 1);
		}
		tokens = tokens->next;
	}
	return (0);
}

int	check_redirects(t_token *tokens)
{
	while (tokens)
	{
		if (tokens->type == REDIRECT_IN || tokens->type == REDIRECT_OUT
			|| tokens->type == REDIRECT_APPEND || tokens->type == HERE_DOC)
		{
			if (!tokens->next)
				return (printf("error: token 'newline'\n"), 1);
			if (tokens->next->type != WORD)
				return (printf("error: near '%s'\n", tokens->next->value), 1);
		}
		tokens = tokens->next;
	}
	return (0);
}

int	pre_parser(const char *input, t_token *tokens)
{
	if ((check_quotes(input)) || (check_pipes(tokens))
		|| (check_redirects(tokens)))
		return (1);
	return (0);
}
