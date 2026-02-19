/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:18:56 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:18:56 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	ft_cd_home(t_shell *shell)
{
	t_env	*home_node;
	t_env	*pwd_node;
	t_env	*oldpwd_node;
	char	*new_cwd;

	home_node = find_env_node(shell->env_list, "HOME");
	if (!home_node)
		return (print_error("cd", NULL, "HOME not set"), 1);
	pwd_node = find_env_node(shell->env_list, "PWD");
	oldpwd_node = find_env_node(shell->env_list, "OLDPWD");
	if (!oldpwd_node)
		add_new_env_node(&shell->env_list, "OLDPWD", shell->cwd);
	else
		update_env_node_value(oldpwd_node, shell->cwd);
	if (chdir(home_node->value) == -1)
		return (print_error("cd", home_node->value, strerror(errno)), 1);
	new_cwd = getcwd(NULL, 0);
	if (!new_cwd)
		return (print_error("cd", NULL, strerror(errno)), 1);
	free(shell->cwd);
	shell->cwd = new_cwd;
	update_env_node_value(pwd_node, new_cwd);
	return (0);
}

static int	ft_cd_prev(t_shell *shell)
{
	t_env	*pwd_node;
	t_env	*oldpwd_node;
	char	*new_cwd;
	char	*old_cwd;

	oldpwd_node = find_env_node(shell->env_list, "OLDPWD");
	if (!oldpwd_node)
		return (print_error("cd", NULL, "OLDPWD not set"), 1);
	pwd_node = find_env_node(shell->env_list, "PWD");
	old_cwd = ft_strdup(shell->cwd);
	if (!old_cwd)
		return (print_error(NULL, NULL, "memory alloc failed"), 1);
	if (chdir(oldpwd_node->value) == -1)
		return (free(old_cwd),
			print_error("cd", oldpwd_node->value, strerror(errno)), 1);
	update_env_node_value(oldpwd_node, old_cwd);
	new_cwd = getcwd(NULL, 0);
	if (!new_cwd)
		return (free(old_cwd), print_error("cd", NULL, strerror(errno)), 1);
	free(shell->cwd);
	shell->cwd = new_cwd;
	update_env_node_value(pwd_node, new_cwd);
	ft_putendl_fd(shell->cwd, STDOUT_FILENO);
	return (free(old_cwd), 0);
}

static int	ft_cd_path(t_shell *shell, char*path)
{
	t_env	*pwd_node;
	t_env	*oldpwd_node;
	char	*new_cwd;
	char	*old_cwd;

	pwd_node = find_env_node(shell->env_list, "PWD");
	oldpwd_node = find_env_node(shell->env_list, "OLDPWD");
	old_cwd = ft_strdup(shell->cwd);
	if (!old_cwd)
		return (print_error(NULL, NULL, "memory alloc failed"), 1);
	if (chdir(path) == -1)
		return (free(old_cwd), print_error("cd", path, strerror(errno)), 1);
	if (!oldpwd_node)
		add_new_env_node(&shell->env_list, "OLDPWD", shell->cwd);
	else
		update_env_node_value(oldpwd_node, old_cwd);
	new_cwd = getcwd(NULL, 0);
	if (!new_cwd)
		return (free(old_cwd), print_error("cd", NULL, strerror(errno)), 1);
	free(shell->cwd);
	shell->cwd = new_cwd;
	update_env_node_value(pwd_node, new_cwd);
	return (free(old_cwd), 0);
}

int	ft_cd(char **args, t_shell *shell)
{
	if (args[1] && args[2])
		return (print_error("cd", NULL, "too many arguments"), 1);
	else if (!args[1] || ft_strcmp(args[1], "~") == 0)
		return (ft_cd_home(shell));
	else if (ft_strcmp(args[1], "-") == 0)
		return (ft_cd_prev(shell));
	else if (args[1][0] == '-' && args[1][1] != '\0')
	{
		ft_putstr_fd("minishell: cd: ", 2);
		ft_putstr_fd(args[1], 2);
		ft_putendl_fd(": invalid option", 2);
		ft_putendl_fd("cd: usage: cd [-L|[-P [-e]] [-@]] [dir]", 2);
		shell->last_exit_status = 2;
		return (2);
	}
	else
		return (ft_cd_path(shell, args[1]));
}
