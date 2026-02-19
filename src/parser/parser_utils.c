/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:25:01 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:25:01 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	get_envlen(const char *name, t_env *env_list)
{
	char	*value;
	int		len;

	value = get_value(env_list, name);
	len = ft_strlen(value);
	free(value);
	return (len);
}

void	append_valenv(const char *name, t_env *env_list, char *result, int *j)
{
	char	*value;
	int		len;

	value = get_value(env_list, name);
	len = ft_strlen(value);
	ft_memcpy(result + *j, value, len);
	*j += ft_strlen(value);
	free(value);
}

t_expander	start_exp(char *result, int *j, t_env *env_list, int last_exit)
{
	t_expander	exp;

	exp.result = result;
	exp.j = j;
	exp.env_list = env_list;
	exp.last_exit = last_exit;
	return (exp);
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

int	process_dollarlen(const char *value, int *i, t_env *env_list, int last_exit)
{
	int		len;
	char	*temp;
	int		start;

	if (!should_expand_here(value, *i))
		return ((*i)++, 1);
	if (value[*i + 1] == '?')
		return (*i += 2, ft_numlen(last_exit));
	else if ((ft_isalpha(value[*i + 1]) || value[*i + 1] == '_'))
	{
		start = ++(*i);
		while (value[*i] && (ft_isalnum(value[*i]) || value[*i] == '_'))
			(*i)++;
		temp = ft_substr(value, start, *i - start);
		len = get_envlen(temp, env_list);
		free(temp);
		return (len);
	}
	else if (value[*i + 1] == '$')
		return (*i += 2, 0);
	else
		return ((*i)++, 1);
}
