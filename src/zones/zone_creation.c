/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zone_creation.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juanp <juanp@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 13:54:16 by juanp             #+#    #+#             */
/*   Updated: 2026/12/29 10:19:15 by juanp            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <sys/mman.h>
#include "zones.h"

/**
 * @brief	Initializes a zone that has just been mapped: its header, and a
 * 			single free block that takes all the remaining space.
 * @param	header	The header of the zone. Must not be `NULL`.
 * @param	zone_size	The total size of the zone in bytes, including its
 * 			header.
 * @param	type	The type of the zone.
 * @note	The zone starts without neighbours: `next` and `prev` are set to
 * 			`NULL`. The first block has the same type as the zone.
 */
MALLOC_NONNULL
static void		init_zone(t_zone_header *header, const size_t zone_size,
	const t_zone_type type)
{
	t_block_header	*block_header;

	header->next = NULL;
	header->prev = NULL;
	header->size = zone_size;
	header->type = type;
	block_header = get_first_header_from_zone(header);
	init_block_header(block_header,
		zone_size - sizeof(t_zone_header) - sizeof(t_block_header), type);
}

t_zone_header	*create_zone(const t_zone_type type,
	const size_t aligned_bytes)
{
	const size_t	zone_size = calc_zone_size(type, aligned_bytes);
	t_zone_header	*mapped_zone;

	if (zone_size == ZONE_SIZE_ERROR)
		return (NULL);
	mapped_zone = (t_zone_header *)mmap(NULL, zone_size,
		PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
	if (mapped_zone == MAP_FAILED)
		return (NULL);
	init_zone(mapped_zone, zone_size, type);
	return (mapped_zone);
}
