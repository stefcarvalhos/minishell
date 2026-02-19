/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tilde.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 22:26:11 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/13 22:39:22 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	should_expand_tilde(const char *str, int pos)
{
	int		i;
	char	quote;

	if (pos > 0 && str[pos - 1] != ' ' && str[pos - 1] != '\t')
		return (0);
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
	return (quote == 0);
}

static void	append_home(t_env *env_list, char *result, int *j)
{
	char	*home;
	int		len;

	home = get_value(env_list, "HOME");
	if (!home || home[0] == '\0')
	{
		free(home);
		return ;
	}
	len = ft_strlen(home);
	ft_memcpy(result + *j, home, len);
	*j += len;
	free(home);
}

void	process_tilde(const char *value, int *i, t_expander *exp)
{
	if (!should_expand_tilde(value, *i))
	{
		exp->result[(*(exp->j))++] = value[(*i)++];
		return ;
	}
	if (value[*i + 1] == '/' || value[*i + 1] == '\0'
		|| value[*i + 1] == ' ' || value[*i + 1] == '\t')
	{
		append_home(exp->env_list, exp->result, exp->j);
		(*i)++;
	}
	else
		exp->result[(*(exp->j))++] = value[(*i)++];
}

int	process_tildelen(const char *value, int *i, t_env *env_list)
{
	char	*home;
	int		len;

	if (!should_expand_tilde(value, *i))
		return ((*i)++, 1);
	if (value[*i + 1] == '/' || value[*i + 1] == '\0'
		|| value[*i + 1] == ' ' || value[*i + 1] == '\t')
	{
		home = get_value(env_list, "HOME");
		len = ft_strlen(home);
		free(home);
		(*i)++;
		return (len);
	}
	return ((*i)++, 1);
}
