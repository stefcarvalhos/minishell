/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 18:03:34 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/13 22:28:39 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_value(t_env *env_list, const char *key)
{
	t_env	*curr;

	curr = env_list;
	while (curr)
	{
		if (curr->key && ft_strcmp(curr->key, key) == 0)
		{
			if (curr->value)
				return (ft_strdup(curr->value));
			else
				return (ft_strdup(""));
		}
		curr = curr->next;
	}
	return (ft_strdup(""));
}

static int	should_expand_here(const char *str, int pos)
{
	int		i;
	char	quote;

	i = 0;
	quote = 0;
	while (i < pos)
	{
		if (!quote && (str[i] == '\'' || str[i] == '\"'))
			quote = str[i];
		else if (quote && str[i] == quote)
			quote = 0;
		i++;
	}
	return (quote != '\'');
}

static void	process_pos_dollar(const char *value, int *i, t_expander *exp)
{
	char	*temp;
	int		start;
	int		len_temp;

	if (value[*i + 1] == '?')
	{
		temp = ft_itoa(exp->last_exit);
		len_temp = ft_strlen(temp);
		ft_memcpy(exp->result + *(exp->j), temp, len_temp);
		*(exp->j) += len_temp;
		free(temp);
		*i += 2;
	}
	else if (ft_isalpha(value[*i + 1]) || value[*i + 1] == '_')
	{
		start = ++(*i);
		while (value[*i] && (ft_isalnum(value[*i]) || value[*i] == '_'))
			(*i)++;
		temp = ft_substr(value, start, *i - start);
		append_valenv(temp, exp->env_list, exp->result, exp->j);
		free(temp);
	}
}

void	process_dollar(const char *value, int *i, t_expander *exp)
{
	if (!should_expand_here(value, *i))
	{
		exp->result[(*(exp->j))++] = value[(*i)++];
		return ;
	}
	else if (value[*i + 1] == '?' || ft_isalpha(value[*i + 1])
		|| value[*i + 1] == '_')
		process_pos_dollar(value, i, exp);
	else if (value[*i + 1] == '$')
	{
		ft_putstr_fd("expansion $$ unsupported - getpid not allowed",
			STDERR_FILENO);
		*i += 2;
	}
	else
		exp->result[(*(exp->j))++] = value[(*i)++];
}

char	*expd_value(const char *value, t_shell *shell)
{
	int			i;
	int			j;
	char		*result;
	int			len;
	t_expander	exp;

	i = 0;
	j = 0;
	if (!value)
		return (NULL);
	len = count_len(value, shell->env_list, shell->last_exit_status);
	result = malloc(len + 1);
	if (!result)
		return (NULL);
	exp = start_exp(result, &j, shell->env_list, shell->last_exit_status);
	while (value[i])
	{
		if (value[i] == '$')
			process_dollar(value, &i, &exp);
		else if (value[i] == '~')
			process_tilde(value, &i, &exp);
		else
			result[j++] = value[i++];
	}
	return ((result[j] = '\0'), result);
}
