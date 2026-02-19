# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/14 16:28:57 by stda-sil          #+#    #+#              #
#    Updated: 2025/11/14 16:28:57 by stda-sil         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell
CC = cc
CFLAGS = -Werror -Wall -Wextra -Iincludes
RM = rm -rf

SRCS =	src/main/main.c \
		src/parser/tokens.c \
		src/parser/tokens_lst.c \
		src/parser/quotes.c \
		src/parser/tilde.c \
		src/cmd/cmd.c \
		src/cmd/cmd_lst.c \
		src/parser/pre_parser.c \
		src/parser/expand.c \
		src/parser/parser_utils.c \
		src/parser/parser_utils2.c \
		src/cmd/io_spec_lst.c \
		src/builtins/cd.c \
		src/builtins/echo.c \
		src/builtins/env.c \
		src/builtins/exit.c \
		src/builtins/export.c \
		src/builtins/pwd.c \
		src/builtins/unset.c \
		src/env_managment/env_init.c \
		src/env_managment/env_node_ops.c \
		src/env_managment/env_parsing.c \
		src/env_managment/env_utils.c \
		src/env_managment/env_vars_ops.c \
		src/error_handling/error_printer.c \
		src/execution/exec_utils.c \
		src/execution/executor.c \
		src/execution/here_doc_utils.c \
		src/execution/path_utils.c \
		src/execution/pipe_orchestrator.c \
		src/execution/pipe_parent_utils.c \
		src/execution/pipe_utils.c \
		src/execution/process.c \
		src/execution/redir_io_ops.c \
		src/execution/redirect_setup.c \
		src/signals/signal_handlers.c \
		src/signals/signal_utils.c \

OBJS = $(SRCS:.c=.o)

LIBFT = libft/libft.a

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(OBJS)
	make -C libft
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -lreadline -o $(NAME)

all: $(NAME)

clean:
	$(RM) $(OBJS)
	make clean -C libft

fclean: clean
	$(RM) $(NAME)
	make fclean -C libft
	
valgrind:
	valgrind --leak-check=full --show-leak-kinds=all --track-fds=yes --suppressions=readline.supp ./$(NAME)

re: fclean all

.PHONY: all clean fclean re
