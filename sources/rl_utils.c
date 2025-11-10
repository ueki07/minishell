/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rl_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aguilleu <aguilleu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 13:16:47 by aguilleu          #+#    #+#             */
/*   Updated: 2025/05/26 15:50:49 by aguilleu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	perm_error(t_minishell *minishell, t_cmd *cmd)
{
	if (!cmd->cmd_path && check_dir(cmd->cmd_name) == 0)
	{
		print_error(cmd->cmd_name);
		if (cmd->cmd_name)
		{
			if (ft_strncmp(cmd->cmd_name, "./", 2) == 0)
				print_error(": No such file or directory\n");
			else
				print_error(": command not found\n");
			free_minishell(minishell);
			exit(127);
		}
	}
	if (check_access(cmd->cmd_path) == 0)
	{
		print_error(cmd->cmd_path);
		free_minishell(minishell);
		perror (" ");
		exit (126);
	}
}

int	good_line(char *content)
{
	if (!content)
		return (0);
	if (content[0] == '\0')
		return (0);
	return (1);
}

void	advance_prompt(t_prompt **prompt, int *j, int i)
{
	while (*prompt && (*j < i))
	{
		*prompt = (*prompt)->next;
		(*j)++;
	}
	if (*prompt && (*prompt)->token == PIPE)
		*prompt = (*prompt)->next;
}
