/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   constants.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juanp <juanp@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 13:34:17 by juanp             #+#    #+#             */
/*   Updated: 2026/12/26 13:47:08 by juanp            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CONSTANTS_H
# define CONSTANTS_H

# define DEFAULT_FD 1
# define ERR_FD 	2

# define TRUE		1
# define FALSE		0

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
 * @brief	The maximum number of bytes a tiny zone is considered to have.
 */
# define TINY_MAX	128
/**
 * @brief	The maximum number of bytes a small zone is considered to have.
 */
# define SMALL_MAX	1024

#endif