/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   block_state.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juanp <juanp@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 17:51:30 by juanp             #+#    #+#             */
/*   Updated: 2026/12/28 17:58:16 by juanp            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "blocks.h"

void	occupy_block(t_block_header *header, const size_t requested_bytes)
{
	header->requested_bytes = requested_bytes;
	header->is_free = FALSE;
}

void	free_block(t_block_header *header)
{
	(void)header;
	// TODO: Change header values to free the block
}
