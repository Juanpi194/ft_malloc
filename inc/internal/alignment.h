/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   alignment.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juanp <juanp@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 17:42:28 by juanp             #+#    #+#             */
/*   Updated: 2026/12/28 01:31:16 by juanp            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ALIGNMENT_H
# define ALIGNMENT_H

# include <stddef.h>
# include <stdint.h>

/**
 * @brief		Value returned by `align_bytes` when the rounded size would not
 * 				fit in a `size_t`.
 * @note		It is `SIZE_MAX` because it can never be a valid result: every
 * 				valid result is a multiple of `ALIGNMENT`, and `SIZE_MAX`
 * 				(all its bits set to 1) is not.
 */
# define ALIGN_ERROR	SIZE_MAX

/**
 * @brief	Function used to round the requested number of bytes by the user
 * 			so it is a multiple of `ALIGNMENT`. 
 * @param	requested_bytes	The number of bytes requested by the user.
 * @return	The smallest multiple of `ALIGNMENT` that is greater than or equal
 * 			to `requested_bytes`. `ALIGN_ERROR` in case
 * 			the value is valid. These are the rounded values that
 * 			do not fit in a `size_t`.
 * @example	align_bytes(20) -> 32
 * 			align_bytes(16) -> 16
 * 			align_bytes(32) -> 32
 * 			align_bytes(33) -> 48
 * 			align_bytes(0) -> 0
 */
size_t	align_bytes(const size_t requested_bytes);

#endif