/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_libasm.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cnascime <cnascime@student.42.rio>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/30 15:27:14 by cnascime          #+#    #+#             */
/*   Updated: 2026/05/30 15:38:10 by cnascime         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

	/* Brinquedo pra montar, brinquedo pra montar,
									não somos objetos que se podem manejar.
																~ Chiquititas */

#ifndef FT_LIBASM_H
# define FT_LIBASM_H

# include <unistd.h>

size_t		ft_strlen(const char *s);
int			ft_strcmp(const char *s1, const char *s2);
char		*ft_strcpy(char *dest, const char *src);
char		*ft_strdup(const char *s);
ssize_t		ft_write(int fd, const void *buf, size_t count);
ssize_t		ft_read(int fd, void *buf, size_t count);

#endif
