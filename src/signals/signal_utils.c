/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stda-sil <stda-sil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:26:02 by stda-sil          #+#    #+#             */
/*   Updated: 2025/11/14 16:26:02 by stda-sil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	set_signal_action(int signo, void (*handler)(int))
{
	struct sigaction	sa;
	int					ret_status;

	ft_bzero(&sa, sizeof(sa));
	sa.sa_handler = handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	ret_status = sigaction(signo, &sa, NULL);
	if (ret_status == -1)
	{
		perror("minishell: sigcation failure");
		return (-1);
	}
	return (0);
}

int	set_signal_default(int signo)
{
	return (set_signal_action(signo, SIG_DFL));
}

int	set_signal_ignore(int signo)
{
	return (set_signal_action(signo, SIG_IGN));
}

int	configure_signals_for_child(void)
{
	if (set_signal_default(SIGINT) != 0)
		return (-1);
	if (set_signal_default(SIGQUIT) != 0)
		return (-1);
	return (0);
}
