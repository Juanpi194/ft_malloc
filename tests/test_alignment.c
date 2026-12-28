/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_alignment.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juanp <juanp@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 14:02:20 by juanp             #+#    #+#             */
/*   Updated: 2026/12/28 17:30:17 by juanp            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>
#include "constants.h"
#include "alignment.h"

int	main(void)
{
	size_t	num_arr[10] = {0, 1, 15, 16, 17, 31, 32, 33, 128, 129};
	size_t	i;
	size_t	result;

	i = 0;
	while (i < 10)
	{
		result = align_bytes(num_arr[i]);
		if (result % ALIGNMENT != 0)
			return (1);
		if (result < num_arr[i])
			return (1);
		if (result - num_arr[i] > ALIGNMENT)
			return (1);
		i++;
	}
	return (0);
}
