/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbiallac <nbiallac@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 00:58:45 by nbiallac          #+#    #+#             */
/*   Updated: 2026/12/04 19:15:12 by nbiallac         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	check_hex(void *savearg)
{
	int	len;
	int	res;

	res = 0;
	len = 0;
	if (!savearg)
		return (ft_putstr("(nil)"));
	len = ft_putstr("0x");
	if (len == -1)
		return (-1);
	res += len;
	len = ft_puthex((unsigned long)savearg, 'p');
	if (len == -1)
		return (-1);
	res += len;
	return (res);
}

static int	check_typ(char c, va_list *args)
{
	if (c == 'c')
		return (ft_putchar(va_arg(*args, int)));
	else if (c == 's')
		return (ft_putstr(va_arg(*args, char *)));
	else if (c == 'd' || c == 'i')
		return (ft_putnbr(va_arg(*args, int)));
	else if (c == 'u')
		return (ft_unsigned_n(va_arg(*args, unsigned int)));
	else if (c == 'X' || c == 'x')
		return (ft_puthex(va_arg(*args, unsigned int), c));
	else if (c == 'p')
	{
		return (check_hex(va_arg(*args, void *)));
	}
	else if (c == '%')
		return (ft_putchar('%'));
	else
	{
		if (ft_putchar('%') == -1)
			return (-1);
		if (ft_putchar(c) == -1)
			return (-1);
	}
	return (2);
}

static int	handle_fmt(const char *format, int *i, va_list *arg)
{
	int	result;

	if (format[*i] == '%' && format[*i + 1] == '\0')
		return (-1);
	if (format[*i] == '%')
	{
		(*i)++;
		result = check_typ(format[*i], arg);
		return (result);
	}
	return (ft_putchar(format[*i]));
}

int	ft_printf(const char *format, ...)
{
	va_list	arg;
	int		i;
	int		len;
	int		res;

	if (!format)
		return (-1);
	va_start(arg, format);
	i = 0;
	len = 0;
	while (format[i])
	{
		res = handle_fmt(format, &i, &arg);
		if (res == -1)
		{
			va_end(arg);
			return (-1);
		}
		len += res;
		i++;
	}
	va_end(arg);
	return (len);
}
