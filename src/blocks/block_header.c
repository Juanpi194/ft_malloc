/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   block_header.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juanp <juanp@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 13:38:33 by juanp             #+#    #+#             */
/*   Updated: 2026/12/28 13:38:42 by juanp            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "blocks.h"

void			*get_block_from_header(t_block_header *header)
{
	return (header + 1);
}

t_block_header	*get_header_from_block(void *block)
{
	return ((t_block_header *)block - 1);
}

void	init_block_header(t_block_header *header,
	const size_t size, const t_zone_type type)
{
	header->signature = SIGNATURE;
	header->next = NULL;
	header->prev = NULL;
	header->size = size;
	header->requested_bytes = 0;
	header->type = type;
	header->is_free = TRUE;
}
