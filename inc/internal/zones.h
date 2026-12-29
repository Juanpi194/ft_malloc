/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zones.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juanp <juanp@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 13:41:11 by juanp             #+#    #+#             */
/*   Updated: 2026/12/29 13:40:39 by juanp            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ZONES_H
# define ZONES_H

# include <stddef.h>
# include <stdint.h>
# include "blocks.h"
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
t_zone_type		get_zone_type(const size_t aligned_bytes);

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
size_t			calc_zone_size(const t_zone_type type,
	const size_t aligned_bytes);

/**
 * @brief	Gets the header of the first block of a zone, which is placed
 * 			right after the header of the zone.
 * @param	zone_header	The zone. Must not be `NULL`.
 * @return	The header of the first block. It is never `NULL`.
 */
MALLOC_NONNULL MALLOC_UNUSED_RESULT
t_block_header	*get_first_header_from_zone(t_zone_header *zone_header);

/**
 * @brief	Maps a new zone of the given type and leaves it ready to use: its
 * 			header is initialized and it holds a single free block that
 * 			takes all the remaining space.
 * @param	type	The type of the zone.
 * @param	aligned_bytes	The size of the only block of the zone, already
 * 			aligned. It is only used when `type` is `LARGE`.
 * @return	The new zone, or `NULL` if its size does not fit in a `size_t`
 * 			or if `mmap` fails.
 * @note	The zone is not linked to any list: the caller has to do it. The
 * 			caller must also keep the returned pointer, as it is the only way
 * 			to `munmap` the zone later.
 */
MALLOC_UNUSED_RESULT
t_zone_header	*create_zone(const t_zone_type type,
	const size_t aligned_bytes);

/**
 * @brief	Gets the first zone of the list of zones of a type.
 * @param	type	The type of the zones.
 * @return	The first zone of the list, which is the one with the lowest
 * 			address, or `NULL` if there are no zones of that type.
 */
MALLOC_UNUSED_RESULT
t_zone_header	*get_zone_head(const t_zone_type type);

/**
 * @brief	Adds a zone to the list of zones of its type, keeping the list
 * 			sorted by increasing address.
 * @param	new_zone_header	The zone to add. Its `type` decides the list, and
 * 			its `next` and `prev` are overwritten.
 * @note	The zone must not be in a list already, and it must not be
 * 			`NULL`.
 */
MALLOC_NONNULL
void			link_new_zone(t_zone_header *new_zone_header);

/**
 * @brief	Looks for a free block with room for `aligned_bytes` in the
 * 			zones of a type, from the lowest address to the highest.
 * @param	type	The type of the zones where to look.
 * @param	aligned_bytes	The size needed, already aligned.
 * @return	The first free block found that has at least `aligned_bytes` of
 * 			data, or `NULL` if there is none or there are no zones of that
 * 			type.
 * @note	It only reads: the block is not split nor marked as used. It is
 * 			not meant for `LARGE`, as those zones are never reused.
 */
MALLOC_UNUSED_RESULT
t_block_header	*search_free_block_in_zones(const t_zone_type type,
	const size_t aligned_bytes);

#endif