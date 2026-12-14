/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgoncal2 <fgoncal2@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/03 20:03:57 by fgoncal2          #+#    #+#             */
/*   Updated: 2026/12/14 21:02:34 by fgoncal2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_simulation	sim;

	if (argc != 9)
		return (print_error("invalid number of args"), 1);
	if (!parse_args(&sim.rules, argv))
		return (1);
	if (!init_simulation(&sim))
		return (print_error("init failed"), 1);
	if (launcher(&sim) != 1)
	{
		cleanup(&sim);
		return (print_error("launcher failed"), 1);
	}
	cleanup(&sim);
	return (0);
}
