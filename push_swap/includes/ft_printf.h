/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edolemai <edolemai@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 07:54:46 by edolemai          #+#    #+#             */
/*   Updated: 2026/12/03 07:54:56 by edolemai         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <stdint.h>
# include <unistd.h>

int		ft_printf(const char *format, ...) __attribute__((format(printf, 1,
					2)));
void	ft_putchar(char c, int *count);
void	ft_putstr(const char *str, int *count);
void	ft_putnbr(long nb, int *count);
void	ft_putnbr_unsigned(unsigned long long nb, int *count);
void	ft_putnbr_base(uintmax_t nb, const char *base, int *count);

#endif