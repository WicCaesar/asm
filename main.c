/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cnascime <cnascime@student.42.rio>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/30 15:27:27 by cnascime          #+#    #+#             */
/*   Updated: 2026/05/30 16:49:47 by cnascime         ###   ########.fr       */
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

static int g_tests_passed = 0;
static int g_tests_total = 0;

#define RED "\033[0;31m"
#define GREEN "\033[0;32m"
#define YELLOW "\033[0;33m"
#define BLUE "\033[0;34m"
#define PURPLE "\033[0;35m"
#define RESET "\033[0m"

/* Helper function to print test results */
static void print_result(const char *test_name, int passed)
{
	g_tests_total++;
	if (passed)
	{
		g_tests_passed++;
		printf("%s[✓]%s %s\n", GREEN, RESET, test_name);
	}
	else
		printf("%s[✗]%s %s\n", RED, RESET, test_name);
};

//! ==================== FT_STRLEN TESTS ====================
static void test_strlen(void)
{
	printf("\n%s=== ft_strlen ===%s\n", YELLOW, RESET);

	print_result("String vazia", ft_strlen("") == strlen(""));

	print_result("Caractere único", ft_strlen("a") == strlen("a"));
	
	print_result("String normal", ft_strlen("Bom dia, estrelinhas!") == strlen("Bom dia, estrelinhas!"));
	
	char long_str[TEST_COUNT + 1];
	memset(long_str, 'W', TEST_COUNT);
	long_str[TEST_COUNT] = '\0';
	print_result("String longa (100 caracteres)", ft_strlen(long_str) == strlen(long_str));
	
	print_result("String com espaços", ft_strlen("  espaços  ") == strlen("  espaços  "));
	
	print_result("Caracteres não imprimíveis", ft_strlen("\t\n\r") == strlen("\t\n\r"));
	
	char non_ascii_str[] = "Olá, coração! Me dá um cafuné? 👋 Igualzinho você fez no Richard Strauß e na Björk Guðmundsdóttir? 🫱🏽‍🫲🏻";
	print_result("Caracteres não ASCII", ft_strlen(non_ascii_str) == strlen(non_ascii_str));
};

//! ==================== FT_STRCPY TESTS ====================
static void test_strcpy(void)
{
	printf("\n%s=== ft_strcpy ===%s\n", YELLOW, RESET);

	char dest[100];
	char dest_orig[100];
	const char *src;

	src = "";
	print_result("String vazia", 
		strcmp(ft_strcpy(dest, src), strcpy(dest_orig, src)) == 0);

	src = "W";
	print_result("Caractere único",
		strcmp(ft_strcpy(dest, src), strcpy(dest_orig, src)) == 0);

	src = "Bom dia, estrelinhas!";
	print_result("String normal",
		strcmp(ft_strcpy(dest, src), strcpy(dest_orig, src)) == 0);

	// Tests if ft_strcpy returns the destination pointer (expected behaviour)
	src = "Vou dar a volta no mundo, eu vou.";
	ft_strcpy(dest, src);
	print_result("Retorno é dest", strcmp(dest, src) == 0);

	char buffer[50] = "original";
	src = "trocado";
	ft_strcpy(buffer, src);
	print_result("Sobrescrevendo o buffer", strcmp(buffer, "trocado") == 0);
};

//! ==================== FT_STRCMP TESTS ====================
static void test_strcmp(void)
{
	printf("\n%s=== ft_strcmp ===%s\n", YELLOW, RESET);

	print_result("Strings iguais", ft_strcmp("Montgomery", "Montgomery") == strcmp("Montgomery", "Montgomery"));

	int ft_res = ft_strcmp("sobra", "cobra");
	int std_res = strcmp("sobra", "cobra");
	print_result("Primeira string maior", (ft_res > 0) == (std_res > 0));

	ft_res = ft_strcmp("cobra", "dobra");
	std_res = strcmp("cobra", "dobra");
	print_result("Primeira string menor", (ft_res < 0) == (std_res < 0));

	ft_res = ft_strcmp("", "sozinho");
	std_res = strcmp("", "sozinho");
	print_result("Uma string vazia", (ft_res < 0) == (std_res < 0));
	
	print_result("Duas strings vazias", ft_strcmp("", "") == strcmp("", ""));

	ft_res = ft_strcmp("cozinha", "cozinho");
	std_res = strcmp("cozinha", "cozinho");
	print_result("Diferença no final", (ft_res > 0) == (std_res > 0));

	ft_res = ft_strcmp("mundo", "imundo");
	std_res = strcmp("mundo", "imundo");
	print_result("Tamanhos diferentes", (ft_res < 0) == (std_res < 0));
};

//! ==================== FT_STRDUP TESTS ====================
static void test_strdup(void)
{
	printf("\n%s=== ft_strdup ===%s\n", YELLOW, RESET);

	char *ft_dup, *std_dup;
	const char *src;

	src = "Ditto, eu escolho você!";
	ft_dup = ft_strdup(src);
	std_dup = strdup(src);
	print_result("String normal", strcmp(ft_dup, std_dup) == 0);
	free(ft_dup);
	free(std_dup);

	src = "";
	ft_dup = ft_strdup(src);
	std_dup = strdup(src);
	print_result("String vazia", strcmp(ft_dup, std_dup) == 0);
	free(ft_dup);
	free(std_dup);

	char long_src[1001];
	memset(long_src, 'Y', 1000);
	long_src[1000] = '\0';
	ft_dup = ft_strdup(long_src);
	std_dup = strdup(long_src);
	print_result("String longa (1000 caracteres)", strcmp(ft_dup, std_dup) == 0);
	free(ft_dup);
	free(std_dup);

	// Tests if the returned pointer is different from the source
	src = "Independência ou morte!";
	ft_dup = ft_strdup(src);
	print_result("Retorna um ponteiro diferente", ft_dup != src);
	free(ft_dup);

	// Modifies copy without affecting the original
	char original[] = "original";
	ft_dup = ft_strdup(original);
	ft_dup[0] = 'O';
	print_result("Cópia independente da original", strcmp(original, "original") == 0);
	free(ft_dup);
};

//! ==================== FT_WRITE TESTS ====================
static void test_write(void)
{
	printf("\n%s=== ft_write ===%s\n", YELLOW, RESET);

	char buf[] = "\t\033[0;35mTambém posso escrever na saída padrão.\033[0m\n";
	ssize_t ft_res, std_res;
	int saved_errno_ft, saved_errno_std;

	ft_res = ft_write(STDOUT_FILENO, buf, strlen(buf));
	std_res = write(STDOUT_FILENO, buf, strlen(buf));
	print_result("Escreve na stdout", ft_res == std_res);

	int fd = open("teste_write.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd >= 0)
	{
		ft_res = ft_write(fd, "O mundo da lua\n", 15);
		close(fd);
		print_result("Escreve no arquivo", ft_res == 15);
		remove("teste_write.txt");
	}
	else
		print_result("Escrevendo no arquivo (ignorado)", 0);

	errno = 0;
	ft_res = ft_write(-1, buf, strlen(buf));
	saved_errno_ft = errno;
	errno = 0;
	std_res = write(-1, buf, strlen(buf));
	saved_errno_std = errno;
	print_result("fd inválido retorna -1", ft_res == -1 && std_res == -1);
	print_result("fd inválido define errno", saved_errno_ft == saved_errno_std);

	ft_res = ft_write(STDOUT_FILENO, buf, 0);
	std_res = write(STDOUT_FILENO, buf, 0);
	print_result("Escreve zero bytes", ft_res == std_res && ft_res == 0);
};

//! ==================== FT_READ TESTS ====================
static void test_read(void)
{
	printf("\n%s=== ft_read ===%s\n", YELLOW, RESET);

	char ft_buf[BUFFER_SIZE];
	char std_buf[BUFFER_SIZE];
	ssize_t ft_res, std_res;
	int saved_errno_ft, saved_errno_std;

	//? Read from stdin (commented out to avoid blocking), Ctrl + / to uncomment
	// printf("\t\033[0;35mEscreva na entrada padrão e dê enter: \033[0;34m");
	// fflush(stdout);
	// ft_res = ft_read(STDIN_FILENO, ft_buf, BUFFER_SIZE - 1);
	// ft_buf[ft_res > 0 ? ft_res : 0] = '\0';
	// printf("\t\033[0;35mft_read leu: %s", ft_buf);
	// print_result("Lê da stdin", ft_res >= 0);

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
		print_result("Lê do arquivo", ft_res == std_res && strcmp(ft_buf, std_buf) == 0);
		remove("teste_read.txt");
	}
	else
		print_result("Lê do arquivo (ignorado)", 0);

	errno = 0;
	ft_res = ft_read(-1, ft_buf, BUFFER_SIZE);
	saved_errno_ft = errno;
	errno = 0;
	std_res = read(-1, std_buf, BUFFER_SIZE);
	saved_errno_std = errno;
	print_result("Retorna -1 para fd inválido", ft_res == -1 && std_res == -1);
	print_result("Define errno para fd inválido", saved_errno_ft == saved_errno_std);

	ft_res = ft_read(STDIN_FILENO, ft_buf, 0);
	std_res = read(STDIN_FILENO, std_buf, 0);
	print_result("Lê zero bytes", ft_res == std_res && ft_res == 0);
};

// ==================== MAIN ====================
int main(void)
{
	printf("\n\n%s╔════════════════════════════════════════╗%s\n", GREEN, RESET);
	printf("%s║   ☙         LIBASM DO AMOR         ❧   ║%s\n", YELLOW, RESET);
	printf("%s╚════════════════════════════════════════╝%s\n\n", RED, RESET);

	test_strlen();
	test_strcpy();
	test_strcmp();
	test_strdup();
	test_write();
	test_read();

	printf("\n%s╔════════════════════════════════════════╗%s\n", YELLOW, RESET);
	printf("%s║   Resultado: %d/%d testes aprovados!   ║%s\n", 
		YELLOW, g_tests_passed, g_tests_total, RESET);
	printf("%s╚════════════════════════════════════════╝%s\n\n", YELLOW, RESET);

	if (g_tests_passed == g_tests_total)
		printf("%s\tTodos os testes passaram!%s\n\n", GREEN, RESET);
	else
		printf("%s\tAlguns testes falharam. 😱%s\n\n", RED, RESET);

	return (g_tests_passed == g_tests_total ? 0 : 1);
};
