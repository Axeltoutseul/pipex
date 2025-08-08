/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: axbaudri <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/23 16:54:51 by axbaudri          #+#    #+#             */
/*   Updated: 2024/12/13 14:06:27 by axbaudri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	send_error(void)
{
	perror("dup2");
	exit(-1);
}

void	exec_parent_process(char **envp, t_pipe *new_pipe)
{
	if (fork() == 0)
	{
		close(new_pipe->fd1);
		close(new_pipe->fds[1]);
		if (dup2(new_pipe->fds[0], 0) == -1)
			send_error();
		close(new_pipe->fds[0]);
		if (dup2(new_pipe->fd2, 1) == -1)
			send_error();
		close(new_pipe->fd2);
		execve(new_pipe->cmd2, new_pipe->second_cmd, envp);
	}
}

void	pipex(char **envp, t_pipe *new_pipe)
{
	int	child_process;

	if (pipe(new_pipe->fds) == -1)
		perror("pipe");
	else
	{
		child_process = fork();
		if (child_process == -1)
			perror("fork");
		else if (child_process == 0)
		{
			close(new_pipe->fd2);
			close(new_pipe->fds[0]);
			if (dup2(new_pipe->fd1, 0) == -1)
				send_error();
			close(new_pipe->fd1);
			if (dup2(new_pipe->fds[1], 1) == -1)
				send_error();
			close(new_pipe->fds[1]);
			execve(new_pipe->cmd1, new_pipe->first_cmd, envp);
		}
		else
			exec_parent_process(envp, new_pipe);
		wait(&child_process);
	}
}

int	main(int argc, char **argv, char **envp)
{
	t_pipe	*new_pipe;

	if (argc != 5)
		perror("You must have 5 arguments");
	else
	{
		new_pipe = init_pipe(argv, envp);
		if (!is_valid(argv, new_pipe))
			check_argv(argv, new_pipe);
		else
			pipex(envp, new_pipe);
		close_files(new_pipe);
		free_pipe(argv, new_pipe);
	}
	return (0);
}

/*int	main(int argc, char **argv, char **envp)
{
	t_pipe	*new_pipe;
	int		i;
	char	*command;

	i = 0;
	command = NULL;
	if (argc != 5)
		perror("You must have 5 arguments");
	else
	{
		new_pipe = init_pipe(argv, envp);
		if (!is_valid(argv, new_pipe))
			check_argv(argv, new_pipe);
		while (new_pipe->second_cmd[i])
			ft_printf("return %s\n", new_pipe->second_cmd[i++]);
		free_pipe(argv, new_pipe);
		free(command);
	}
	return (0);
}*/
