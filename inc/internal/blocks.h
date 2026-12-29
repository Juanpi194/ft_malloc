/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::	*/
/*	blocks.h											:+:	  :+:	:+:	*/
/*													+:+ +:+		 +:+	 */
/*	By: juanp <juanp@student.42.fr>				+#+  +:+		+#+		*/
/*												+#+#+#+#+#+	+#+			*/
/*	Created: 2026/12/27 23:02:47 by juanp			 #+#	#+#			 */
/*	Updated: 2026/12/28 00:56:01 by juanp			###	########.fr		*/
/*																			*/
/* ************************************************************************** */

#ifndef BLOCKS_H
# define BLOCKS_H

# include <stddef.h>
# include "enums.h"
# include "attributes.h"

# define SIGNATURE	12345678987654321UL

/**
 * @brief	Metadata placed right before the data of every block. It keeps
 * 			the blocks of a zone linked, in the same order they have in memory.
 * @note	It is 48 bytes long (see the `_Static_assert` below), without any
 * 			padding. The header of the next block is always at the address
 * 			of the data of this one plus `size`.
 */
typedef struct s_block_header
{
	/**
	 * @brief	Integrity check. It is the first field on purpose: an overflow
	 * 			from the data of the previous block reaches it first. Any value
	 * 			other than the expected one means the header has been corrupted.
	 */
	unsigned long			signature;
	/**
	 * @brief	Header of the next block in the same zone (higher address), or
	 * 			`NULL` if this is the last one.
	 */
	struct s_block_header	*next;
	/**
	 * @brief	Header of the previous block in the same zone (lower address),
	 * 			or `NULL` if this is the first one.
	 */
	struct s_block_header	*prev;
	/**
	 * @brief	Bytes of data of the block, without the header. Always a
	 * 			multiple of `ALIGNMENT`.
	 */
	size_t					size;
	/**
	 * @brief	Bytes the user asked for the last time, before aligning them. It
	 * 			is what `show_alloc_mem` prints.
	 */
	size_t					requested_bytes;
	/**
	 * @brief	Type of the zone where the block is placed. It is not deduced
	 * 			from `requested_bytes` because `realloc` can change that value
	 * 			without moving the block.
	 */
	t_zone_type				type;
	/**
	 * @brief	`1` if the block is free, `0` if it is in use.
	 */
	int						is_free;
}	MALLOC_ALIGNED t_block_header;

_Static_assert(sizeof(t_block_header) == 48,
				"t_block_header must be 48 bytes");
_Static_assert(offsetof(t_block_header, signature) == 0,
				"signature must be the first field of t_block_header");

/**
 * @brief	Gets the address of the data of a block from its header.
 * @param	header	The header of the block. Must not be `NULL`.
 * @return	The address of the first byte of data, which is placed right
 *			after the header (`sizeof(t_block_header)` bytes after it).
 * @note	It is the address `malloc` returns to the user.
 */
MALLOC_NONNULL MALLOC_UNUSED_RESULT
void			*get_block_from_header(t_block_header *header);

/**
 * @brief	Gets the header of a block from the address of its data.
 * @param	block	The address of the data of the block, as returned by
 *					`malloc`. Must not be `NULL`.
 * @return	The header placed right before the data.
 * @note	It does not check that `block` was really returned by `malloc`.
 *			Reading the header of an invalid address is undefined behavior.
 */
MALLOC_NONNULL MALLOC_UNUSED_RESULT
t_block_header	*get_header_from_block(void *block);

/**
 * @brief	Initializes a header as a free block, without neighbors and
 * 			without requested bytes.
 * @param	header	The address where the header is written. Must not be
 * 			`NULL`, must be aligned to `ALIGNMENT` and must have `size` bytes
 * 			of memory available right after it.
 * @param	size	Bytes of data of the block, without the header. It must
 * 			already be a multiple of `ALIGNMENT`: it is neither aligned nor
 * 			checked here.
 * @param	type	Type of the zone where the block is placed.
 * @note	`next` and `prev` are set to `NULL`: linking the block with its
 * 			neighbors is up to the caller. `requested_bytes` is `0` and
 * 			`is_free` is `TRUE` until the block is marked as in use.
 */
MALLOC_NONNULL
void			init_block_header(t_block_header *header,
	const size_t size, const t_zone_type type);

/**
 * @brief	Splits a block in two: the first one keeps `aligned_bytes` of
 * 			data and the second one is a new free block with what is left.
 * @param	header	The block to split. Must not be `NULL`.
 * @param	aligned_bytes	The bytes of data the first block keeps. It must
 * 			already be a multiple of `ALIGNMENT`.
 * @return	`TRUE` if the block was split, `FALSE` if it was not possible and
 * 			nothing changed (see `can_split`).
 * @note	When it returns `TRUE`, the new block is `header->next`. The
 * 			`is_free` of the original block is not modified, so it can also
 * 			be used on blocks that are in use.
 */
MALLOC_NONNULL
int				split_block(t_block_header *header,
	const size_t aligned_bytes);

/**
 * @brief	Marks a free block as in use and saves the bytes the user asked
 * 			for.
 * @param	header	The block to occupy. Must not be `NULL`.
 * @param	requested_bytes	The bytes the user asked for, before aligning
 * 			them. It is what `show_alloc_mem` prints.
 * @note	Nothing is checked here: the caller must guarantee that the block
 * 			is free and that `requested_bytes`, once aligned to `ALIGNMENT`,
 * 			is not bigger than the `size` of the block. The block is not
 * 			split: call `split_block` before if there is space left.
 */
MALLOC_NONNULL
void			occupy_block(t_block_header *header,
	const size_t requested_bytes);

/**
 * @brief	Looks for the first free block, going through a chain of blocks,
 * 			that has room for `aligned_bytes`.
 * @param	first_header	The block where the search starts. Must not be
 * 			`NULL`.
 * @param	aligned_bytes	The size needed, already aligned.
 * @return	The first block that is free and has at least `aligned_bytes` of
 * 			data, or `NULL` if there is none.
 * @note	It only reads: the block is not split nor marked as used. The
 * 			caller does that with `split_block` and `occupy_block`. A block
 * 			with exactly `aligned_bytes` is valid.
 */
MALLOC_NONNULL MALLOC_UNUSED_RESULT
t_block_header	*search_free_block(t_block_header *first_header,
	const size_t aligned_bytes);

#endif