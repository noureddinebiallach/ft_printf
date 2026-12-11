/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbiallac <nbiallac@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 07:54:05 by nbiallac          #+#    #+#             */
/*   Updated: 2026/12/02 21:19:55 by nbiallac         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	print_arr(char *arr, int *res, int *i)
{
	int	a;

	a = 0;
	while (*i > 0)
	{
		a = ft_putchar(arr[--*(i)]);
		if (a == -1)
			return (-1);
		*res += a;
	}
	return (*res);
}

int	ft_putnbr(int n)
{
	char	arr[10];
	long	nb;
	int		res;
	int		i;

	nb = n;
	i = 0;
	res = 0;
	if (nb == 0)
		return (ft_putchar('0'));
	if (nb < 0)
	{
		res = ft_putchar('-');
		if (res == -1)
			return (-1);
		nb = -nb;
	}
	while (nb > 0)
	{
		arr[i++] = (nb % 10) + '0';
		nb = nb / 10;
	}
	return (print_arr(arr, &res, &i));
}
