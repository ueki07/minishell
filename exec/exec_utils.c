/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aguilleu <aguilleu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 13:31:15 by aguilleu          #+#    #+#             */
/*   Updated: 2025/05/26 15:45:17 by aguilleu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	close_two_fd(int fd1, int fd2)
{
	if (fd1 > -1)
		close(fd1);
	if (fd2 > -1)
		close(fd2);
	return (0);
}

void	close_fds(t_cmd *cmd)
{
	t_cmd	*tmp;

	tmp = cmd;
	if (tmp->infile)
	{
		if (tmp->infile_fd > -1)
			close(tmp->infile_fd);
	}
	if (tmp->outfile)
	{
		if (tmp->outfile_fd > -1)
			close(tmp->outfile_fd);
	}
}

int	check_access(char *path)
{
	if (!path)
		return (0);
	if ((access(path, F_OK) == 0) && (access(path, X_OK) == 0))
		return (1);
	return (0);
}

void	check_cmd_error(t_minishell *minishell, t_cmd *cmd)
{
	if (check_dir(cmd->cmd_name))
	{
		free_minishell(minishell);
		exit (126);
	}
	if ((cmd->infile || cmd->outfile) && !cmd->cmd_name)
	{
		free_minishell(minishell);
		exit (0);
	}
	perm_error(minishell, cmd);
}

void	close_pipe(int *prev_pipe, t_cmd *cmd, int nb, int pipefd[2])
{
	if ((*prev_pipe) != -1)
		close((*prev_pipe));
	if (cmd->cmd_nb < nb)
		(*prev_pipe) = pipefd[0];
	if (pipefd[1] != -1)
		close(pipefd[1]);
	if (cmd->cmd_nb == nb && (*prev_pipe) != -1)
	{
		close(pipefd[0]);
		close((*prev_pipe));
	}
}
