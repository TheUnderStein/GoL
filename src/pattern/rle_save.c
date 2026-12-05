/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rle_save.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 17:00:09 by adeville          #+#    #+#             */
/*   Updated: 2026/12/05 14:20:44 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pattern.h"

static void write_run(SDL_IOStream *io, size_t count, char tab);

static void write_rule(SDL_IOStream *io, Uint16 birth, Uint16 survive);

static void write_row(SDL_IOStream *row, t_pattern *p, size_t y);

t_error rle_save(const char *path);

t_error save_path(char *buffer, size_t size);
