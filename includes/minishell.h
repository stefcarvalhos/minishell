/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:12:03 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:12:03 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "../libft/libft.h"
# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <signal.h>
# include <errno.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <fcntl.h>
# include <limits.h>

# define HD_TEMP_NAME "/tmp/.minishell_hd_temp"

extern volatile int	g_received_signal;

typedef enum e_token_type
{
	WORD,
	PIPE,
	REDIRECT_IN,
	REDIRECT_OUT,
	REDIRECT_APPEND,
	HERE_DOC
}	t_token_type;

typedef struct s_token
{
	char			*value;
	t_token_type	type;
	struct s_token	*next;
}	t_token;

typedef struct s_io_spec
{
	int					fd_target;
	t_token_type		redir_op;
	char				*pathname;
	struct s_io_spec	*next;
}	t_io_spec;

typedef struct s_env
{
	char			*key;
	char			*value;
	struct s_env	*next;
}	t_env;

typedef struct s_cmd
{
	char			**args;
	t_io_spec		*redirections;
	struct s_cmd	*next;
}	t_cmd;

typedef struct s_shell
{
	t_env	*env_list;
	int		last_exit_status;
	char	*cwd;
	int		in_execution;
	int		stdin_backup;
	int		stdout_backup;
	char	*line;
	pid_t	*pids;
	t_cmd	*cmds_head;
}	t_shell;

typedef struct s_expander
{
	char	*result;
	int		*j;
	t_env	*env_list;
	int		last_exit;
}	t_expander;

t_io_spec		*new_io_spec(int fd_target, t_token_type op, char *pathname);
void			io_spec_add_back(t_io_spec **lst, t_io_spec *new);
void			free_io_spec_list(t_io_spec *lst);

t_token			*new_token(char *token, t_token_type type);
void			tokenadd_back(t_token **lst, t_token *new);
void			free_tokenlst(t_token *lst);

char			*get_tokens(char *input, int *i, int start);
t_token_type	type_token(char *token);
void			add_token(char *input, int *i, t_token **lst);
t_token			*break_token(char *input);
void			expd_tokens(t_token **tokens, t_shell *shell);

char			*clean_quotes(char *word);
void			rmv_quotes_tokens(t_token *tokens);
int				check_quoted(char *str);

t_cmd			*new_cmd(void);
void			cmdadd_back(t_cmd **lst, t_cmd *new);
void			free_cmdlst(t_cmd *lst);
void			add_arg(t_cmd *cmd, char *arg);
int				handle_token_redirec(t_cmd *curr, t_token **token);
void			handle_token_wordorpipe(t_cmd **curr, t_cmd **cmd_list,
					t_token **token);
void			handle_token(t_cmd **curr, t_cmd **cmd_list, t_token **token);
t_cmd			*token_parse(t_token *tokens);

int				check_quotes(const char *input);
int				check_pipes(t_token *tokens);
int				check_redirects(t_token *tokens);
int				pre_parser(const char *input, t_token *tokens);

char			*get_value(t_env *env_list, const char *key);
int				count_len(const char *value, t_env *env_list, int last_exit);
void			process_dollar(const char *value, int *i, t_expander *exp);
char			*expd_value(const char *value, t_shell *shell);

int				get_envlen(const char *name, t_env *env_list);
void			append_valenv(const char *name, t_env *env_list, char *result,
					int *j);
t_expander		start_exp(char *result, int *j, t_env *env_list, int last_exit);
int				process_dollarlen(const char *value, int *i, t_env *env_list,
					int last_exit);
void			handle_expansion(t_token **tokens, t_token *curr,
					char *expanded, t_token *next);
void			connect_tokens(t_token **tokens, t_token *curr,
					t_token *new_tokens, t_token *next);

void			process_tilde(const char *value, int *i, t_expander *exp);
int				process_tildelen(const char *value, int *i, t_env *env_list);

int				ft_env(t_shell *shell);
int				ft_echo(char **args, t_shell *shell);
int				is_numeric(char *str);
int				ft_exit(char **args, t_shell *shell);
void			exec_exit(t_cmd *cmd, t_shell *shell,
					int stdin_fd, int stdout_fd);
int				ft_pwd(t_shell *shell);
int				ft_cd(char **args, t_shell *shell);
int				ft_unset(char **args, t_shell *shell);
int				ft_is_valid_varname(char *cmd, char *arg);
void			sort_env(char **array);
void			print_env(t_env *env_list);
int				ft_export_arg(char *arg, t_env **env_list);
int				ft_export(char **args, t_shell *shell);

t_env			*env_init(char **envp);
t_env			*new_env_node(const char *env_curr_str);
void			env_lstadd_back(t_env **lst, t_env *new_node);
void			free_env_list(t_env *head);
int				env_extract(const char *env_curr_str, char **key_out,
					char **value_out);
int				get_env_list_size(t_env *env_list);
char			*create_env_string(char *key, char *value);
char			**env_to_char_array(t_env *env_list);
int				export_env_value(t_env **env_list, const char *key,
					const char *value, int has_equal);
t_env			*find_env_node(t_env *env_list, const char *key);
void			update_env_node_value(t_env *node, const char *new_value);
int				add_new_env_node(t_env **env_list, const char *key,
					const char *value);
int				set_env_value(t_env **env_list, const char *key,
					const char *value);
char			*get_env_value(const char *key, t_shell *shell);

void			print_error(char *cmd, char *arg, char *msg);

void			ft_free_char_array(char **arr);
void			handle_execution_error(char *command, t_shell *shell,
					t_cmd *cmds);
int				is_builtin(char *cmd);
int				execute_builtin(char **args, t_shell *shell);
void			free_close(t_shell *shell, t_cmd *cmds);

int				execute_single_command(t_cmd *cmd, t_shell *shell);
int				restore_close_fds(int stdin_fd, int stdout_fd);
int				count_args(char **args);
int				exec_builtin(t_cmd *cmd, t_shell *shell);
int				execute_commands(t_cmd *cmds, t_shell *shell);

int				handle_here_doc(t_io_spec *redir);

char			**split_path(char *path_env);
char			*build_full_path(char *directory, char *command);
char			*search_path(char **directories, char *command);
char			*find_executable(char *command, t_shell *shell);

int				wait_error(int *i, int count, pid_t *pids, int *last_exit);
int				exec_pipe(t_cmd *cmds, t_shell *shell);

pid_t			create_child_process_pipe(t_cmd *cmd, t_shell *shell,
					int pipe_in, int pipe_out);
void			pipe_close_fds(int *in_ptr, int out_fd, int next_in);
int				wait_pipes(pid_t *pids, int count, t_shell *shell);

int				safe_pipe(int *pipefd);
void			safe_close_fd(int fd);
void			close_unused_fds(void);
int				determine_exit_status(int status);
pid_t			*alloc_pids(t_cmd *cmds, int *count_out);

void			child_configure(t_cmd *cmd, t_shell *shell,
					int pipe_in, int pipe_out);
void			child_routine(t_cmd *cmd, t_shell *shell,
					int pipe_in, int pipe_out);
int				redirect_child_pipe(int p_in, int p_out);

int				open_target_file(t_io_spec *redir);
int				safe_dup2(int old_fd, int new_fd);

int				handle_single_redir(t_io_spec *redir, t_shell *shell);
int				setup_redirections(t_cmd *cmd, t_shell *shell);
int				only_redir(t_cmd *cmds, t_shell *shell);

void			handle_sigint_interact(int sig);
void			handle_sigint_exec(int sig);
void			setup_signal_handlers(void);
int				set_handler_interact(void);
int				set_handler_exec(void);
int				set_signal_action(int signo, void (*handler)(int));
int				set_signal_default(int signo);
int				set_signal_ignore(int signo);
int				configure_signals_for_child(void);

void			minishell_loop(t_shell *shell);
t_cmd			*parser_main(char *line, t_shell *shell);
int				main(int argc, char **argv, char **envp);

#endif