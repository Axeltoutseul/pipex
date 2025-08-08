/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_argv.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: axbaudri <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/13 10:55:01 by axbaudri          #+#    #+#             */
/*   Updated: 2024/10/02 14:57:25 by axbaudri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	is_valid(char **argv, t_pipe *pipe)
{
	if (pipe->fd1 == -1 || pipe->fd2 == -1 || ft_strcmp(argv[1], argv[4]) == 0
		|| !existing_command(pipe->splitted_path, pipe->first_cmd[0])
		|| !existing_command(pipe->splitted_path, pipe->second_cmd[0]))
		return (0);
	return (1);
}

void	check_argv(char **argv, t_pipe *pipe)
{
	if (pipe->fd1 == -1)
		perror("The first filepath isn't valid");
	else if (!existing_command(pipe->splitted_path, pipe->first_cmd[0])
		|| !existing_command(pipe->splitted_path, pipe->second_cmd[0]))
		perror("At least one command isn't valid");
	else if (pipe->fd2 == -1 && ft_strcmp(argv[1], argv[4]) != 0)
		perror("The second filepath isn't valid");
	else if (ft_strcmp(argv[1], argv[4]) == 0)
		perror("The infile and the outfile must be differents");
}

int	check_path_validity(char *cmd)
{
	if (access(cmd, F_OK | X_OK) == -1 || !ft_strlen(ft_strrchr(cmd, '/') + 1))
		return (0);
	return (1);
}

int	existing_command(char **paths, char *cmd)
{
	int		i;
	int		result;
	char	*cmd_path;

	i = 0;
	if (!cmd)
		return (0);
	if (ft_strchr(cmd, '/'))
		return (check_path_validity(cmd));
	while (paths[i])
	{
		cmd_path = ft_strjoin(paths[i], cmd);
		if (!cmd_path)
			return (0);
		result = access(cmd_path, F_OK | X_OK);
		free(cmd_path);
		if (result == 0)
			return (1);
		i++;
	}
	return (0);
}
