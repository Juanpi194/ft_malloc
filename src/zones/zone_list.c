/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zone_list.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juanp <juanp@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 10:37:30 by juanp             #+#    #+#             */
/*   Updated: 2026/12/29 13:40:35 by juanp            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "zones.h"

typedef struct s_zone_lists
{
	t_zone_header	*tiny_head;
	t_zone_header	*small_head;
	t_zone_header	*large_head;
}	t_zone_lists;

static t_zone_lists	g_zones;

/**
 * @brief	Gets the address of the variable that holds the first zone of
 * 			the list of a type.
 * @param	type	The type of the zones.
 * @return	The address of that variable, which is never `NULL`. The
 * 			variable itself is `NULL` while there are no zones of that type.
 * @note	It is private to this file on purpose: whoever has that address
 * 			can change the whole list.
 */
MALLOC_UNUSED_RESULT MALLOC_RETURNS_NONNULL
static t_zone_header	**get_zone_head_address(const t_zone_type type)
{
	if (type == TINY)
		return (&g_zones.tiny_head);
	if (type == SMALL)
		return (&g_zones.small_head);
	return (&g_zones.large_head);
}

t_zone_header			*get_zone_head(const t_zone_type type)
{
	return (*get_zone_head_address(type));
}

void					link_new_zone(t_zone_header *new_zone_header)
{
	t_zone_header	**current;
	t_zone_header	*previous;

	current = get_zone_head_address(new_zone_header->type);
	previous = NULL;
	while (*current && *current < new_zone_header)
	{
		previous = *current;
		current = &((*current)->next);
	}
	new_zone_header->prev = previous;
	new_zone_header->next = *current;
	*current = new_zone_header;
	if (new_zone_header->next)
		new_zone_header->next->prev = new_zone_header;
}

t_block_header			*search_free_block_in_zones(const t_zone_type type,
	const size_t aligned_bytes)
{
	t_zone_header	*zone_header;
	t_block_header	*free_block;

	zone_header = get_zone_head(type);
	while (zone_header)
	{
		free_block = search_free_block(
			get_first_header_from_zone(zone_header), aligned_bytes);
		if (free_block)
			return (free_block);
		zone_header = zone_header->next;
	}
	return (NULL);
}
