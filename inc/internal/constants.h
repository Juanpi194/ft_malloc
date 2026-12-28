/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   constants.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juanp <juanp@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 14:31:26 by juanp             #+#    #+#             */
/*   Updated: 2026/12/28 20:09:26 by juanp            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CONSTANTS_H
# define CONSTANTS_H

# define DEFAULT_FD 1
# define ERR_FD 	2

# define TRUE		1
# define FALSE		0

# define DEFAULT_PAGE_SIZE	4096L

/**
 * @brief	Memory alignment requirement in bytes (16 bytes for 64-bit systems).
 */
# define ALIGNMENT	16

/**
 * @brief	Requested by the subject. The minimum number of blocks that
 * 			each zone must contain.
 */
# define BLOCKS_PER_ZONE	100

/**
 * @brief	The maximum number of requested bytes for a tiny zone.
 */
# define TINY_MAX	128
/**
 * @brief	The maximum number of requested bytes for a small zone.
 */
# define SMALL_MAX	1024

_Static_assert(TINY_MAX % ALIGNMENT == 0,
	"TINY_MAX value must be aligned to ALIGNMENT");
_Static_assert(SMALL_MAX % ALIGNMENT == 0,
	"SMALL_MAX value must be aligned to ALIGNMENT");

#endif