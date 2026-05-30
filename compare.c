/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main2.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cnascime <cnascime@student.42.rio>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/30 16:29:40 by cnascime          #+#    #+#             */
/*   Updated: 2026/05/30 16:53:50 by cnascime         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_libasm.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define TEST_COUNT 100
#define BUFFER_SIZE 1024

#define RED "\033[0;31m"
#define GREEN "\033[0;32m"
#define YELLOW "\033[0;33m"
#define BLUE "\033[0;34m"
#define PURPLE "\033[0;35m"
#define RESET "\033[0m"

/* Helper to print comparison results */
static void print_comparison(const char *test_name, const char *desc,
	const char *ft_result, const char *std_result)
{
	printf("\n%s=== %s: %s ===%s\n", YELLOW, test_name, desc, RESET);
	printf("%s  ft_%s: \"%s\"%s\n", GREEN, test_name, ft_result, RESET);
	printf("%s  %s:    \"%s\"%s\n", BLUE, test_name, std_result, RESET);
}

static void print_comparison_int(const char *test_name, const char *desc,
	long ft_result, long std_result)
{
	printf("\n%s=== %s: %s ===%s\n", YELLOW, test_name, desc, RESET);
	printf("%s  ft_%s: %ld%s\n", GREEN, test_name, ft_result, RESET);
	printf("%s  %s:    %ld%s\n", BLUE, test_name, std_result, RESET);
}

//! ==================== FT_STRLEN TESTS ====================
static void test_strlen(void)
{
	printf("\n%s╔════════════════════════════════════════╗%s\n", PURPLE, RESET);
	printf("%s║                FT_STRLEN               ║%s\n", PURPLE, RESET);
	printf("%s╚════════════════════════════════════════╝%s\n", PURPLE, RESET);

	print_comparison_int("strlen", "String vazia", ft_strlen(""), strlen(""));
	print_comparison_int("strlen", "Caractere único", ft_strlen("a"), strlen("a"));
	print_comparison_int("strlen", "String normal",
		ft_strlen("Bom dia, estrelinhas!"), strlen("Bom dia, estrelinhas!"));
	
	char long_str[TEST_COUNT + 1];
	memset(long_str, 'W', TEST_COUNT);
	long_str[TEST_COUNT] = '\0';
	print_comparison_int("strlen", "String longa",
		ft_strlen(long_str), strlen(long_str));
	
	print_comparison_int("strlen", "String com espaços",
		ft_strlen("  espaços  "), strlen("  espaços  "));
	
	print_comparison_int("strlen", "Não imprimíveis",
		ft_strlen("\t\n\r"), strlen("\t\n\r"));
}

//! ==================== FT_STRCPY TESTS ====================
static void test_strcpy(void)
{
	printf("\n%s╔════════════════════════════════════════╗%s\n", PURPLE, RESET);
	printf("%s║                FT_STRCPY               ║%s\n", PURPLE, RESET);
	printf("%s╚════════════════════════════════════════╝%s\n", PURPLE, RESET);

	char dest[100];
	char dest_orig[100];
	const char *src;

	src = "";
	print_comparison("strcpy", "String vazia",
		ft_strcpy(dest, src), strcpy(dest_orig, src));

	src = "W";
	print_comparison("strcpy", "Caractere único",
		ft_strcpy(dest, src), strcpy(dest_orig, src));

	src = "Bom dia, estrelinhas!";
	print_comparison("strcpy", "String normal",
		ft_strcpy(dest, src), strcpy(dest_orig, src));

	src = "Vou dar a volta no mundo, eu vou.";
	ft_strcpy(dest, src);
	strcpy(dest_orig, src);
	print_comparison("strcpy", "Retorno é dest", dest, dest_orig);

	char buffer[50] = "original";
	char buffer_orig[50] = "original";
	src = "trocado";
	ft_strcpy(buffer, src);
	strcpy(buffer_orig, src);
	print_comparison("strcpy", "Sobrescrevendo o buffer", buffer, buffer_orig);
}

//! ==================== FT_STRCMP TESTS ====================
static void test_strcmp(void)
{
	printf("\n%s╔════════════════════════════════════════╗%s\n", PURPLE, RESET);
	printf("%s║                FT_STRCMP               ║%s\n", PURPLE, RESET);
	printf("%s╚════════════════════════════════════════╝%s\n", PURPLE, RESET);

	print_comparison_int("strcmp", "Strings iguais",
		ft_strcmp("Montgomery", "Montgomery"),
		strcmp("Montgomery", "Montgomery"));

	print_comparison_int("strcmp", "Primeira maior",
		ft_strcmp("sobra", "cobra"),
		strcmp("sobra", "cobra"));

	print_comparison_int("strcmp", "Primeira menor",
		ft_strcmp("cobra", "dobra"),
		strcmp("cobra", "dobra"));

	print_comparison_int("strcmp", "Uma string vazia",
		ft_strcmp("", "sozinho"),
		strcmp("", "sozinho"));

	print_comparison_int("strcmp", "Duas strings vazias",
		ft_strcmp("", ""),
		strcmp("", ""));

	print_comparison_int("strcmp", "Diferença no final",
		ft_strcmp("cozinha", "cozinho"),
		strcmp("cozinha", "cozinho"));

	print_comparison_int("strcmp", "Tamanhos diferentes",
		ft_strcmp("mundo", "imundo"),
		strcmp("mundo", "imundo"));
}

//! ==================== FT_STRDUP TESTS ====================
static void test_strdup(void)
{
	printf("\n%s╔════════════════════════════════════════╗%s\n", PURPLE, RESET);
	printf("%s║                FT_STRDUP               ║%s\n", PURPLE, RESET);
	printf("%s╚════════════════════════════════════════╝%s\n", PURPLE, RESET);

	char *ft_dup, *std_dup;
	const char *src;

	src = "Ditto, eu escolho você!";
	ft_dup = ft_strdup(src);
	std_dup = strdup(src);
	print_comparison("strdup", "String normal", ft_dup, std_dup);
	free(ft_dup);
	free(std_dup);

	src = "";
	ft_dup = ft_strdup(src);
	std_dup = strdup(src);
	print_comparison("strdup", "String vazia", ft_dup, std_dup);
	free(ft_dup);
	free(std_dup);

	char long_src[1001];
	memset(long_src, 'Y', 1000);
	long_src[1000] = '\0';
	ft_dup = ft_strdup(long_src);
	std_dup = strdup(long_src);
	printf("\n%s=== strdup: String longa (1000 chars) ===%s\n", YELLOW, RESET);
	printf("%s  ft_strdup: [primeiros 20] %.20s...%s\n", GREEN, ft_dup, RESET);
	printf("%s  strdup:    [primeiros 20] %.20s...%s\n", BLUE, std_dup, RESET);
	free(ft_dup);
	free(std_dup);

	src = "Independência ou morte!";
	ft_dup = ft_strdup(src);
	std_dup = strdup(src);
	printf("\n%s=== strdup: Ponteiro diferente ===%s\n", YELLOW, RESET);
	printf("%s  ft_strdup ptr: %p (src: %p)%s\n", GREEN, (void *)ft_dup, (void *)src, RESET);
	printf("%s  strdup ptr:    %p (src: %p)%s\n", BLUE, (void *)std_dup, (void *)src, RESET);
	free(ft_dup);
	free(std_dup);
}

//! ==================== FT_WRITE TESTS ====================
static void test_write(void)
{
	printf("\n%s╔════════════════════════════════════════╗%s\n", PURPLE, RESET);
	printf("%s║                 FT_WRITE               ║%s\n", PURPLE, RESET);
	printf("%s╚════════════════════════════════════════╝%s\n", PURPLE, RESET);

	char buf[] = "\t\033[0;35mTambém posso escrever na saída padrão.\033[0m\n";
	ssize_t ft_res, std_res;
	int saved_errno_ft, saved_errno_std;

	printf("\n%s=== write: stdout ===%s\n", YELLOW, RESET);
	printf("%s  ft_write: ", GREEN);
	fflush(stdout);
	ft_res = ft_write(STDOUT_FILENO, buf, strlen(buf));
	printf("%s  write:    ", BLUE);
	fflush(stdout);
	std_res = write(STDOUT_FILENO, buf, strlen(buf));
	printf("%s  ft_write retornou: %zd%s\n", GREEN, ft_res, RESET);
	printf("%s  write retornou:    %zd%s\n", BLUE, std_res, RESET);

	int fd = open("teste_write.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd >= 0)
	{
		ft_res = ft_write(fd, "O mundo da lua\n", 15);
		close(fd);
		print_comparison_int("write", "Escreve no arquivo", ft_res, 15);
		remove("teste_write.txt");
	}

	errno = 0;
	ft_res = ft_write(-1, buf, strlen(buf));
	saved_errno_ft = errno;
	errno = 0;
	std_res = write(-1, buf, strlen(buf));
	saved_errno_std = errno;
	print_comparison_int("write", "fd inválido (retorno)", ft_res, std_res);
	printf("%s  ft_write errno: %d (%s)%s\n", GREEN, saved_errno_ft, strerror(saved_errno_ft), RESET);
	printf("%s  write errno:    %d (%s)%s\n", BLUE, saved_errno_std, strerror(saved_errno_std), RESET);

	ft_res = ft_write(STDOUT_FILENO, buf, 0);
	std_res = write(STDOUT_FILENO, buf, 0);
	print_comparison_int("write", "Zero bytes", ft_res, std_res);
}

//! ==================== FT_READ TESTS ====================
static void test_read(void)
{
	printf("\n%s╔════════════════════════════════════════╗%s\n", PURPLE, RESET);
	printf("%s║                 FT_READ                ║%s\n", PURPLE, RESET);
	printf("%s╚════════════════════════════════════════╝%s\n", PURPLE, RESET);

	char ft_buf[BUFFER_SIZE];
	char std_buf[BUFFER_SIZE];
	ssize_t ft_res, std_res;
	int saved_errno_ft, saved_errno_std;

	// Create test file
	int fd = open("teste_read.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd >= 0)
	{
		write(fd, "Um, dois, testando!\n\t\tSom, som!", 31);
		close(fd);
	}

	fd = open("teste_read.txt", O_RDONLY);
	if (fd >= 0)
	{
		memset(ft_buf, 0, BUFFER_SIZE);
		memset(std_buf, 0, BUFFER_SIZE);
		ft_res = ft_read(fd, ft_buf, BUFFER_SIZE - 1);
		lseek(fd, 0, SEEK_SET);
		std_res = read(fd, std_buf, BUFFER_SIZE - 1);
		close(fd);
		
		printf("\n%s=== read: Lê do arquivo ===%s\n", YELLOW, RESET);
		printf("%s  ft_read: \"%s\"%s\n", GREEN, ft_buf, RESET);
		printf("%s  read:    \"%s\"%s\n", BLUE, std_buf, RESET);
		printf("%s  ft_read retornou: %zd%s\n", GREEN, ft_res, RESET);
		printf("%s  read retornou:    %zd%s\n", BLUE, std_res, RESET);
		remove("teste_read.txt");
	}

	errno = 0;
	ft_res = ft_read(-1, ft_buf, BUFFER_SIZE);
	saved_errno_ft = errno;
	errno = 0;
	std_res = read(-1, std_buf, BUFFER_SIZE);
	saved_errno_std = errno;
	print_comparison_int("read", "Retorno de fd inválido", ft_res, std_res);
	printf("%s  ft_read errno: %d (%s)%s\n", GREEN, saved_errno_ft, strerror(saved_errno_ft), RESET);
	printf("%s  read errno:    %d (%s)%s\n", BLUE, saved_errno_std, strerror(saved_errno_std), RESET);

	ft_res = ft_read(STDIN_FILENO, ft_buf, 0);
	std_res = read(STDIN_FILENO, std_buf, 0);
	print_comparison_int("read", "Zero bytes", ft_res, std_res);
}

// ==================== MAIN ====================
int main(void)
{
	printf("\n\n%s╔════════════════════════════════════════╗%s\n", GREEN, RESET);
	printf("%s║   ☙    LIBASM MODO COMPARAÇÃO    ❧     ║%s\n", YELLOW, RESET);
	printf("%s╚════════════════════════════════════════╝%s\n\n", RED, RESET);

	printf("%s\tMinhas funções em verde%s\n", GREEN, RESET);
	printf("%s\tBiblioteca padrão em azul%s\n", BLUE, RESET);

	test_strlen();
	test_strcpy();
	test_strcmp();
	test_strdup();
	test_write();
	test_read();

	return (0);
}

