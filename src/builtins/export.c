/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:20:01 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:20:01 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	sort_env(char **array)
{
	int		i;
	int		j;
	char	*temp;

	i = 0;
	while (array[i])
	{
		j = i + 1;
		while (array[j])
		{
			if (ft_strcmp(array[i], array[j]) > 0)
			{
				temp = array[i];
				array[i] = array[j];
				array[j] = temp;
			}
			j++;
		}
		i++;
	}
}

void	print_env(t_env *env_list)
{
	char	**array;
	int		i;
	char	*equal;

	array = env_to_char_array(env_list);
	if (!array)
		return (print_error(NULL, NULL, "memory alloc failed"));
	sort_env(array);
	i = 0;
	while (array[i])
	{
		equal = ft_strchr(array[i], '=');
		if (equal)
			printf("declare -x %.*s=\"%s\"\n", (int)(equal - array[i]),
				array[i], equal + 1);
		else
			printf("declare -x %s\n", array[i]);
		i++;
	}
	ft_free_char_array(array);
}

static int	should_ignore_export(char *key, char *value)
{
	if (ft_strcmp(key, "_") == 0)
	{
		free(key);
		if (value)
			free(value);
		return (1);
	}
	return (0);
}

int	ft_export_arg(char *arg, t_env **env_list)
{
	char	*key;
	char	*value;
	char	*equal_sign;
	int		exit_status;

	exit_status = 0;
	equal_sign = ft_strchr(arg, '=');
	if (!env_extract(arg, &key, &value))
		return (print_error(NULL, NULL, "memory alloc failed"), 1);
	if (should_ignore_export(key, value))
		return (0);
	if (ft_is_valid_varname("export", key) != 0)
	{
		free(key);
		if (value)
			free(value);
		return (1);
	}
	if (export_env_value(env_list, key, value, equal_sign != NULL) != 0)
		exit_status = 1;
	free(key);
	if (value)
		free(value);
	return (exit_status);
}

int	ft_export(char **args, t_shell *shell)
{
	int		i;
	int		exit_status;

	if (!shell || !shell->env_list)
		return (0);
	exit_status = 0;
	if (!args[1])
		print_env(shell->env_list);
	else
	{
		i = 1;
		while (args[i])
		{
			if (ft_export_arg(args[i], &shell->env_list))
				exit_status = 1;
			i++;
		}
	}
	return (exit_status);
}
