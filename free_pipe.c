/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_pipe.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: axbaudri <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/13 15:54:15 by axbaudri          #+#    #+#             */
/*   Updated: 2024/10/22 15:53:15 by axbaudri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	count_strings2(char const *str, char c)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	if (str[0] != c && str[0] != '\0')
	{
		count++;
		i++;
	}
	while (str[i])
	{
		if (str[i] == c && (str[i + 1] != c && str[i + 1] != '\0'))
			count++;
		i++;
	}
	return (count);
}

void	free_array(char **strs, int size)
{
	int	i;

	i = 0;
	if (!strs)
		return ;
	while (i < size)
		free(strs[i++]);
	free(strs);
}

void	free_pipe(char **argv, t_pipe *new_pipe)
{
	int	size;
	int	length_first_cmd;
	int	length_second_cmd;

	size = count_lines(new_pipe->splitted_path);
	length_first_cmd = count_strings2(argv[2], ' ');
	length_second_cmd = count_strings2(argv[3], ' ');
	free(new_pipe->cmd1);
	free(new_pipe->cmd2);
	free_array(new_pipe->splitted_path, size);
	free_array(new_pipe->first_cmd, length_first_cmd);
	free_array(new_pipe->second_cmd, length_second_cmd);
	free(new_pipe);
}

void	close_files(t_pipe *new_pipe)
{
	close(new_pipe->fd1);
	close(new_pipe->fd2);
	close(new_pipe->fds[0]);
	close(new_pipe->fds[1]);
}
