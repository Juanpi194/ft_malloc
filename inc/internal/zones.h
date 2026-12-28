/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zones.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juanp <juanp@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 13:41:11 by juanp             #+#    #+#             */
/*   Updated: 2026/12/28 20:39:19 by juanp            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ZONES_H
# define ZONES_H

# include <stddef.h>
# include "enums.h"
# include "attributes.h"

# define ZONE_SIZE_ERROR	SIZE_MAX

typedef struct s_zone_header
{
	struct s_zone_header	*next;
	struct s_zone_header	*prev;
	size_t					size;
	t_zone_type				type;
}	MALLOC_ALIGNED t_zone_header;

_Static_assert(sizeof(t_zone_header) == 32,
				"t_zone_header must be 32 bytes");

/**
 * @brief	Decides which type of zone a block of `aligned_bytes` belongs to.
 * @param	aligned_bytes	The size of the block, already aligned with
 * 			`align_bytes`.
 * @return	`TINY` if it is not bigger than `TINY_MAX`, `SMALL` if it is not
 * 			bigger than `SMALL_MAX`, and `LARGE` otherwise.
 */
MALLOC_UNUSED_RESULT
t_zone_type	get_zone_type(const size_t aligned_bytes);

/**
 * @brief	Calculates the size in bytes of the zone to map for a type,
 * 			rounded up to a multiple of the page size.
 * @param	type	The type of the zone.
 * @param	aligned_bytes	The size of the only block of the zone, already
 * 			aligned. It is only used when `type` is `LARGE`.
 * @return	The size of the zone, or `ZONE_SIZE_ERROR` if it does not fit in
 * 			a `size_t`.
 * @note	`TINY` and `SMALL` zones have room for `BLOCKS_PER_ZONE` blocks of
 * 			their maximum size, with the headers of the blocks and of the
 * 			zone. A `LARGE` zone has room for one block. The page size comes
 * 			from `sysconf`, and `DEFAULT_PAGE_SIZE` is used if it fails.
 */
MALLOC_UNUSED_RESULT
size_t		get_zone_size(const t_zone_type type, const size_t aligned_bytes);

#endif