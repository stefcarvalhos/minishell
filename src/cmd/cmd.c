/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:20:31 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:20:31 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	add_arg(t_cmd *cmd, char *arg)
{
	int		len;
	int		i;
	char	**args;

	len = 0;
	if (cmd->args)
	{
		while (cmd->args[len])
			len++;
	}
	args = malloc(sizeof(char *) * (len + 2));
	if (!args)
		return ;
	i = 0;
	while (i < len)
	{
		args[i] = cmd->args[i];
		i++;
	}
	args[len] = arg;
	args[len + 1] = NULL;
	if (cmd->args)
		free (cmd->args);
	cmd->args = args;
}

int	handle_token_redirec(t_cmd *curr, t_token **token)
{
	t_token		*t;
	t_token		*next_token;
	int			fd_target;
	t_io_spec	*new_redir;

	t = *token;
	next_token = t->next;
	if (!next_token || next_token->type != WORD)
		return (0);
	if (t->type == REDIRECT_IN || t->type == HERE_DOC)
		fd_target = STDIN_FILENO;
	else
		fd_target = STDOUT_FILENO;
	new_redir = new_io_spec(fd_target, t->type, next_token->value);
	if (!new_redir)
		return (0);
	io_spec_add_back(&curr->redirections, new_redir);
	*token = next_token->next;
	return (1);
}

void	handle_token_wordorpipe(t_cmd **curr, t_cmd **cmd_list, t_token **token)
{
	if ((*token)->type == WORD)
	{
		if ((*token)->value)
			add_arg(*curr, ft_strdup((*token)->value));
	}
	else if ((*token)->type == PIPE)
	{
		*curr = new_cmd();
		cmdadd_back(cmd_list, *curr);
	}
	*token = (*token)->next;
}

void	handle_token(t_cmd **curr, t_cmd **cmd_list, t_token **token)
{
	t_token		*t;

	t = *token;
	if (!t)
		return ;
	if (t->type == REDIRECT_IN || t->type == REDIRECT_OUT
		|| t->type == REDIRECT_APPEND || t->type == HERE_DOC)
	{
		if (handle_token_redirec(*curr, token))
			return ;
	}
	handle_token_wordorpipe(curr, cmd_list, token);
}

t_cmd	*token_parse(t_token *tokens)
{
	t_cmd	*cmd_list;
	t_cmd	*curr;

	cmd_list = NULL;
	curr = new_cmd();
	cmdadd_back(&cmd_list, curr);
	while (tokens)
		handle_token(&curr, &cmd_list, &tokens);
	return (cmd_list);
}
