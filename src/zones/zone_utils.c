/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zone_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juanp <juanp@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 09:47:28 by juanp             #+#    #+#             */
/*   Updated: 2026/12/29 10:14:28 by juanp            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdint.h>
#include "zones.h"

t_zone_type	get_zone_type(const size_t aligned_bytes)
{
	if (aligned_bytes <= TINY_MAX)
		return (TINY);
	if (aligned_bytes <= SMALL_MAX)
		return (SMALL);
	return (LARGE);
}

size_t		calc_zone_size(const t_zone_type type, const size_t aligned_bytes)
{
	size_t	size;
	long	page_size;

	if (type == TINY)
		size = sizeof(t_zone_header) + BLOCKS_PER_ZONE *
		(sizeof(t_block_header) + TINY_MAX);
	else if (type == SMALL)
		size = sizeof(t_zone_header) + BLOCKS_PER_ZONE *
		(sizeof(t_block_header) + SMALL_MAX);
	else
	{
		if (aligned_bytes > (
			SIZE_MAX - sizeof(t_zone_header) - sizeof(t_block_header)))
			return (ZONE_SIZE_ERROR);
		size = sizeof(t_zone_header) + sizeof(t_block_header) + aligned_bytes;
	}
	page_size = sysconf(_SC_PAGE_SIZE);
	if (page_size <= 0)
		page_size = DEFAULT_PAGE_SIZE;
	if (size % page_size == 0)
		return (size);
	if (size > SIZE_MAX - (page_size - 1))
		return (ZONE_SIZE_ERROR);
	return (page_size * (size / page_size + 1));
}

t_block_header	*get_first_header_from_zone(t_zone_header *zone_header)
{
	return ((t_block_header *)(zone_header + 1));
}
