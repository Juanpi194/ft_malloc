/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   alignment.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juanp <juanp@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 17:34:54 by juanp             #+#    #+#             */
/*   Updated: 2026/12/28 01:30:52 by juanp            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "alignment.h"
#include "constants.h"

size_t	align_bytes(const size_t requested_bytes)
{
	size_t	aligned_bytes;

	if (requested_bytes % ALIGNMENT == 0)
		return (requested_bytes);
	if (requested_bytes > SIZE_MAX - ALIGNMENT)
		return (ALIGN_ERROR);
	aligned_bytes = (requested_bytes / ALIGNMENT + 1) * ALIGNMENT;
	return (aligned_bytes);
}
