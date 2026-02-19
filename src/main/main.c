/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:23:56 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:23:56 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

volatile int	g_received_signal = 0;

t_cmd	*parser_main( char *line, t_shell *shell)
{
	t_token	*tokens;
	t_cmd	*cmds;

	cmds = NULL;
	tokens = break_token(line);
	if (pre_parser(line, tokens) == 0)
	{
		expd_tokens(&tokens, shell);
		rmv_quotes_tokens(tokens);
		cmds = token_parse(tokens);
	}
	free_tokenlst(tokens);
	return (cmds);
}

static int	check_loop(char *line, t_shell *shell)
{
	if (g_received_signal == SIGINT)
	{
		shell->last_exit_status = 130;
		g_received_signal = 0;
	}
	if (!line)
	{
		printf("exit\n");
		return (1);
	}
	return (0);
}

void	minishell_loop(t_shell *shell)
{
	char	*line;
	t_cmd	*cmds;

	while (1)
	{
		line = readline("minishell> ");
		if (check_loop(line, shell))
			break ;
		if (line[0] == '\0')
		{
			free(line);
			continue ;
		}
		add_history(line);
		cmds = parser_main(line, shell);
		if (cmds)
			execute_commands(cmds, shell);
		free_cmdlst(cmds);
		free(line);
	}
	rl_clear_history();
}

static int	start_shell(t_shell *shell)
{
	shell->cwd = getcwd(NULL, 0);
	if (!shell->cwd)
	{
		perror("minishell: getcdw");
		return (free_env_list(shell->env_list), 1);
	}
	shell->last_exit_status = 0;
	shell->in_execution = 0;
	shell->stdin_backup = dup(STDIN_FILENO);
	shell->stdout_backup = dup(STDOUT_FILENO);
	shell->pids = NULL;
	shell->cmds_head = NULL;
	return (0);
}

int	main(int argc, char **argv, char **envp)
{
	t_shell	shell;

	(void)argc;
	(void)argv;
	setup_signal_handlers();
	shell.env_list = env_init(envp);
	if (!shell.env_list)
		return (1);
	start_shell(&shell);
	minishell_loop(&shell);
	free_env_list(shell.env_list);
	free(shell.cwd);
	close(shell.stdin_backup);
	close(shell.stdout_backup);
	return (rl_clear_history(), shell.last_exit_status);
}
