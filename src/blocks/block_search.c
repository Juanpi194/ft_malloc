/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   block_search.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juanp <juanp@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 12:56:56 by juanp             #+#    #+#             */
/*   Updated: 2026/12/29 13:06:58 by juanp            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "blocks.h"

t_block_header	*search_free_block(t_block_header *first_header,
	const size_t aligned_bytes)
{
	t_block_header	*current_header;

	current_header = first_header;
	while (current_header)
	{
		if (current_header->is_free && current_header->size >= aligned_bytes)
			return (current_header);
		current_header = current_header->next;
	}
	return (NULL);
}
