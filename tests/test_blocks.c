/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_blocks.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juanp <juanp@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 14:02:23 by juanp             #+#    #+#             */
/*   Updated: 2026/12/28 17:42:50 by juanp            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>
#include "blocks.h"

static int	test_init_block_header(t_block_header *header)
{
	const size_t		size = ALIGNMENT * 2;
	const t_zone_type	type = TINY;

	if (!header)
		return (1);
	init_block_header(header, size, type);
	if (header->signature != SIGNATURE)
		return (1);
	if (header->next != NULL)
		return (1);
	if (header->prev != NULL)
		return (1);
	if (header->size != size)
		return (1);
	if (header->requested_bytes != 0)
		return (1);
	if (header->type != type)
		return (1);
	if (header->is_free != TRUE)
		return (1);
	return (0);
}

int	main(void)
{
	t_block_header	header;
	void			*block;

	block = ((t_block_header *)&header) + 1;
	if (get_block_from_header(&header) != block)
		return (1);
	if (get_header_from_block(block) != &header)
		return (1);
	if (test_init_block_header(&header) == 1)
		return (1);
	return (0);
}
