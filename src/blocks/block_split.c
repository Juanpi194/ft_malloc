/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   block_split.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juanp <juanp@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 14:11:09 by juanp             #+#    #+#             */
/*   Updated: 2026/12/28 17:25:13 by juanp            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "blocks.h"

/**
 * @brief	Checks if a block can be split in two, the first one with
 * 			`aligned_bytes` of data and the second one with what is left.
 * @param	header	The block to split. Must not be `NULL`.
 * @param	aligned_bytes	The bytes of data the first block keeps. It must
 * 			already be a multiple of `ALIGNMENT`.
 * @return	`TRUE` if the second block fits: there is room for its header and
 * 			at least `ALIGNMENT` bytes of data. `FALSE` otherwise.
 * @note	`aligned_bytes` is compared with `size` first, because
 * 			subtracting a bigger number from a `size_t` does not give a
 * 			negative number but wraps around to a huge one, and the block
 * 			would be wrongly accepted.
 */
MALLOC_NONNULL
static int	can_split(const t_block_header *header,
	const size_t aligned_bytes)
{
	if (aligned_bytes > header->size)
		return (FALSE);
	if (header->size - aligned_bytes < sizeof(t_block_header) + ALIGNMENT)
		return (FALSE);
	return (TRUE);
}

int			split_block(t_block_header *header,
	const size_t aligned_bytes)
{
	t_block_header	*new_block_header;
	size_t			new_block_size;

	if (!can_split(header, aligned_bytes))
		return (FALSE);
	new_block_header = (t_block_header *)(
		((unsigned char *)(header + 1)) + aligned_bytes);
	new_block_size = header->size - aligned_bytes - sizeof(t_block_header);
	init_block_header(new_block_header, new_block_size, header->type);
	header->size = aligned_bytes;
	new_block_header->prev = header;
	new_block_header->next = header->next;
	header->next = new_block_header;
	if (new_block_header->next)
		new_block_header->next->prev = new_block_header;
	return (TRUE);
}
