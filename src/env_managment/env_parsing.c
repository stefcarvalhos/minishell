/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_parsing.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:22:19 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:22:19 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	env_extract(const char *env_curr_str, char **key_out, char **value_out)
{
	char	*equal_sign;

	*key_out = NULL;
	*value_out = NULL;
	equal_sign = ft_strchr(env_curr_str, '=');
	if (equal_sign != NULL)
	{
		*key_out = ft_substr(env_curr_str, 0, equal_sign - env_curr_str);
		if (!(*key_out))
			return (0);
		*value_out = ft_strdup(equal_sign + 1);
		if (!(*value_out))
			return (free(*key_out), *key_out = NULL, 0);
	}
	else
	{
		*key_out = ft_strdup(env_curr_str);
		if (!(*key_out))
			return (0);
		*value_out = NULL;
	}
	return (1);
}
