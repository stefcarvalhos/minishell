/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quotes.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:25:15 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:25:15 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	should_skip_quote_prefix(char *word, int i)
{
	if (word[i] == '$' && (word[i + 1] == '\'' || word[i + 1] == '\"'))
		return (1);
	return (0);
}

char	*clean_quotes(char *word)
{
	int		i;
	int		j;
	char	quote;
	char	*dest;

	i = -1;
	j = 0;
	quote = 0;
	if (!word)
		return (NULL);
	dest = malloc(ft_strlen(word) + 1);
	if (!dest)
		return (NULL);
	while (word[++i])
	{
		if (!quote && should_skip_quote_prefix(word, i) && ++i)
			continue ;
		if (!quote && (word[i] == '\'' || word[i] == '\"'))
			quote = word[i];
		else if (quote && word[i] == quote)
			quote = 0;
		else
			dest[j++] = word[i];
	}
	return (dest[j] = '\0', dest);
}

void	rmv_quotes_tokens(t_token *tokens)
{
	t_token	*curr;
	char	*rmv;

	curr = tokens;
	while (curr)
	{
		if (curr->value)
		{
			rmv = clean_quotes(curr->value);
			free(curr->value);
			curr->value = rmv;
		}
		curr = curr->next;
	}
}

int	check_quoted(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\"' || str[i] == '\'')
			return (1);
		i++;
	}
	return (0);
}
