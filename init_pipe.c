/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_pipe.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: axbaudri <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/13 15:30:39 by axbaudri          #+#    #+#             */
/*   Updated: 2024/10/02 14:58:56 by axbaudri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

t_pipe	*init_pipe(char **argv, char **envp)
{
	t_pipe	*pipe;

	pipe = (t_pipe *)malloc(sizeof(t_pipe));
	if (!pipe)
		return (NULL);
	pipe->first_cmd = ft_split(argv[2], ' ');
	pipe->second_cmd = ft_split(argv[3], ' ');
	pipe->splitted_path = split_path(envp);
	pipe->cmd1 = find_path(pipe->splitted_path, pipe->first_cmd[0]);
	pipe->cmd2 = find_path(pipe->splitted_path, pipe->second_cmd[0]);
	pipe->fd1 = open(argv[1], O_RDONLY);
	if (pipe->fd1 != -1 && pipe->cmd1 && pipe->cmd2
		&& ft_strcmp(argv[1], argv[4]) != 0
		&& existing_command(pipe->splitted_path, pipe->first_cmd[0])
		&& existing_command(pipe->splitted_path, pipe->second_cmd[0]))
		pipe->fd2 = open(argv[4], O_RDWR | O_TRUNC | O_CREAT, 0640);
	else
		pipe->fd2 = -1;
	pipe->fds[0] = pipe->fd1;
	pipe->fds[1] = pipe->fd2;
	return (pipe);
}

char	**split_path(char **envp)
{
	int		i;
	char	**splitted_path;

	i = 0;
	while (ft_strncmp(envp[i], "PATH=", 5) != 0)
		i++;
	splitted_path = ft_split(envp[i] + 5, ':');
	i = 0;
	while (splitted_path[i])
	{
		splitted_path[i] = join_and_free(splitted_path[i], "/");
		i++;
	}
	return (splitted_path);
}
