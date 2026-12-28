/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_get_zone_type.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juanp <juanp@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 14:02:14 by juanp             #+#    #+#             */
/*   Updated: 2026/12/28 14:08:19 by juanp            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "zones.h"

int	main(void)
{
	size_t		num_arr[5] = {16, 128, 144, 1024, 1040};
	size_t		i;
	t_zone_type	result;

	i = 0;
	while (i < 5)
	{
		result = get_zone_type(num_arr[i]);
		if (num_arr[i] <= TINY_MAX && result != TINY)
			return (1);
		if (num_arr[i] > TINY_MAX &&
			num_arr[i] <= SMALL_MAX && result != SMALL)
			return (1);
		if (num_arr[i] > SMALL_MAX && result != LARGE)
			return (1);
		i++;
	}
	return (0);
}
