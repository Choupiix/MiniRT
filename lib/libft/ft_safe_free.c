/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_safe_free.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 18:01:47 by yanli             #+#    #+#             */
/*   Updated: 2025/08/09 16:32:14 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_free_str(char **s)
{
	if (!s || !*s)
		return ;
	free(*s);
	*s = NULL;
}

void	ft_free_pstr(char ***s)
{
	size_t	i;

	i = 0;
	if (!s || !*s)
		return ;
	while ((*s)[i])
		ft_free_str(&(*s)[i++]);
	free(*s);
	*s = NULL;
}

void	ft_free_p2str(char ****s)
{
	size_t	i;

	i = 0;
	if (!s || !*s)
		return ;
	while ((*s)[i])
		ft_free_pstr(&(*s)[i++]);
	free(*s);
	*s = NULL;
}

void	ft_free_pids(pid_t **pids)
{
	if (!pids || !*pids)
		return ;
	free(*pids);
	*pids = NULL;
}

void	close_fd(int *fd)
{
	if (!fd || *fd < 0)
		return ;
	close(*fd);
	*fd = -1;
}
