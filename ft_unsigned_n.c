/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_unsigned_n.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbiallac <nbiallac@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:54:22 by nbiallac          #+#    #+#             */
/*   Updated: 2026/12/02 21:18:35 by nbiallac         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_unsigned_n(unsigned int n)
{
	int	a;
	int	res;

	res = 0;
	if (n >= 10)
	{
		res = ft_unsigned_n(n / 10);
		if (res == -1)
			return (-1);
	}
	a = ft_putchar((n % 10) + '0');
	if (a == -1)
		return (-1);
	return (res + a);
}
