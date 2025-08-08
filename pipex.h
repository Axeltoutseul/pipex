/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: axbaudri <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/09 18:56:21 by axbaudri          #+#    #+#             */
/*   Updated: 2024/10/22 15:53:11 by axbaudri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H
# include "libft/libft.h"
# include <sys/wait.h>
# include <sys/types.h>

typedef struct s_pipe
{
	int		fd1;
	int		fd2;
	int		fds[2];
	char	*cmd1;
	char	*cmd2;
	char	**splitted_path;
	char	**first_cmd;
	char	**second_cmd;
}	t_pipe;

void	check_argv(char **argv, t_pipe *pipe);
int		check_path_validity(char *cmd);
void	close_files(t_pipe *new_pipe);
int		count_lines(char **lines);
int		count_strings2(char const *str, char c);
void	exec_parent_process(char **envp, t_pipe *new_pipe);
int		existing_command(char **paths, char *cmd);
char	*find_path(char **splitted_path, char *cmd);
void	free_array(char **strs, int size);
void	free_pipe(char **argv, t_pipe *new_pipe);
int		ft_strcmp(const char *s1, const char *s2);
t_pipe	*init_pipe(char **argv, char **envp);
int		is_valid(char **argv, t_pipe *pipe);
void	pipex(char **envp, t_pipe *new_pipe);
char	*save_text(int fd);
void	send_error(void);
char	**split_path(char **envp);

#endif
