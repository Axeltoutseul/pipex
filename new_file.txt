/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_content.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: axbaudri <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/30 14:18:37 by axbaudri          #+#    #+#             */
/*   Updated: 2024/10/02 14:10:01 by axbaudri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	ft_strcmp(const char *s1, const char *s2)
{
	int				i;

	i = 0;
	while (s1[i] && s1[i] == s2[i])
		i++;
	return (s1[i] - s2[i]);
}

int	count_lines(char **strs)
{
	int	i;

	i = 0;
	while (strs[i])
		i++;
	return (i);
}

char	*save_text(int fd)
{
	char	*content;
	char	*line;

	line = get_next_line(fd);
	content = (char *)ft_calloc(1, 1);
	while (line)
	{
		content = join_and_free(content, line);
		free(line);
		line = get_next_line(fd);
	}
	free(line);
	return (content);
}

char	*find_path(char **splitted_path, char *cmd)
{
	int		i;
	int		result;
	char	*existing_path;

	i = 0;
	result = -1;
	if (!cmd)
		return (NULL);
	if (ft_strchr(cmd, '/'))
		return (ft_strdup(cmd));
	else
	{
		while (result == -1 && i < count_lines(splitted_path))
		{
			existing_path = ft_strjoin(splitted_path[i], cmd);
			result = access(existing_path, F_OK | X_OK);
			if (result == -1)
				free(existing_path);
			i++;
		}
		if (result == -1)
			return (NULL);
	}
	return (existing_path);
}
