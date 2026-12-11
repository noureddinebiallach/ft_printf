/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_puthex.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbiallac <nbiallac@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 08:05:21 by nbiallac          #+#    #+#             */
/*   Updated: 2026/12/02 21:13:55 by nbiallac         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_puthex(unsigned long hexa, char c)
{
	const char	*base;
	int			len;
	int			j;

	len = 0;
	j = 0;
	if (c == 'X')
		base = "0123456789ABCDEF";
	else
		base = "0123456789abcdef";
	if (hexa >= 16)
	{
		len = ft_puthex((hexa / 16), c);
		if (len == -1)
			return (-1);
	}
	j = ft_putchar(base[hexa % 16]);
	if (j == -1)
		return (-1);
	return (len + j);
}
