/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   attributes.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juanp <juanp@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 14:29:34 by juanp             #+#    #+#             */
/*   Updated: 2026/12/28 01:00:27 by juanp            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ATTRIBUTES_H
# define ATTRIBUTES_H

# include "constants.h"

#define MALLOC_COLD				__attribute__((cold))
#define MALLOC_NONNULL			__attribute__((nonnull))
#define MALLOC_DEPRECATED		__attribute__((deprecated))
#define MALLOC_ERROR(msg)		__attribute__((error(msg)))
#define MALLOC_UNUSED_RESULT	__attribute__((warn_unused_result))
#define MALLOC_RETURNS_NONNULL	__attribute__((returns_nonnull))
#define MALLOC_ALWAYS_INLINE	__attribute__((__always_inline__))
#define MALLOC_CONSTRUCTOR		__attribute__((constructor))
#define MALLOC_ALIGNED			__attribute__((aligned(ALIGNMENT)))

#endif