/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:23:09 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:23:09 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	**split_path(char *path_env)
{
	char	**directories;

	if (!path_env)
		return (NULL);
	directories = ft_split(path_env, ':');
	if (!directories)
		return (NULL);
	return (directories);
}

char	*build_full_path(char *directory, char *command)
{
	char	*path_with_slash;
	char	*full_path;

	if ((!directory) || (!command))
		return (NULL);
	path_with_slash = ft_strjoin(directory, "/");
	if (!path_with_slash)
		return (NULL);
	full_path = ft_strjoin(path_with_slash, command);
	if (!full_path)
		return (NULL);
	free(path_with_slash);
	return (full_path);
}

char	*search_path(char **directories, char *command)
{
	char	*full_path;
	int		i;

	i = 0;
	while (directories[i])
	{
		full_path = build_full_path(directories[i], command);
		if ((full_path) && (access(full_path, X_OK) == 0))
			return (full_path);
		if (full_path)
			free(full_path);
		i++;
	}
	return (NULL);
}

char	*find_executable(char *command, t_shell *shell)
{
	char	*path_env;
	char	**directories;
	char	*found_path;

	if (ft_strchr(command, '/'))
	{
		if (access(command, X_OK) == 0)
			return (ft_strdup(command));
		return (NULL);
	}
	path_env = get_env_value("PATH", shell);
	if (!path_env)
		return (NULL);
	directories = split_path(path_env);
	if (!directories)
		return (NULL);
	found_path = search_path(directories, command);
	ft_free_char_array(directories);
	return (found_path);
}
