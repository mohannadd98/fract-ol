/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   num_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabuqare  <mabuqare@student.42amman.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 14:44:41 by mabuqare          #+#    #+#             */
/*   Updated: 2025/12/03 19:19:24 by mabuqare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static int	skip_spaces(const char *nptr, int *i)
{
	while (nptr[*i] && (nptr[*i] == 32 || (nptr[*i] >= 9 && nptr[*i] <= 13)))
		(*i)++;
	return (0);
}

static int	sign_state(const char *nptr, int *i)
{
	int	sign;

	sign = 1;
	if (nptr[*i] && (nptr[*i] == '+' || nptr[*i] == '-'))
	{
		if (nptr[*i] == '-')
			sign *= -1;
		(*i)++;
	}
	return (sign);
}

static double	parse_decimal(const char *nptr, int *i)
{
	double	decimal;
	double	divisor;

	decimal = 0.0;
	divisor = 10.0;
	if (nptr[*i] == '.')
	{
		(*i)++;
		while (nptr[*i] && nptr[*i] >= '0' && nptr[*i] <= '9')
		{
			decimal += (nptr[*i] - '0') / divisor;
			divisor *= 10.0;
			(*i)++;
		}
	}
	return (decimal);
}

double	ft_atof(const char *nptr)
{
	int		i;
	int		sign;
	double	result;
	double	decimal;

	i = 0;
	result = 0.0;
	skip_spaces(nptr, &i);
	sign = sign_state(nptr, &i);
	while (nptr[i] && nptr[i] >= '0' && nptr[i] <= '9')
	{
		result *= 10.0;
		result += (nptr[i] - '0');
		i++;
	}
	decimal = parse_decimal(nptr, &i);
	return ((result + decimal) * sign);
}
