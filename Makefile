MAKEFLAGS	= --silent

NAME		= libasm.a

# Compiler and assembler
ASM_COMPILE	= nasm
C_COMPILE	= gcc
AR			= ar rcs

# Flags
ASM_FLAGS	= -f elf64
C_FLAGS		= -Wall -Wextra -Werror

# Directories
SOURCESPATH	= ./
OBJECTSPATH	= objects/

# Files
ASM_LIST	= ft_strlen.s ft_strcmp.s ft_strcpy.s ft_strdup.s ft_read.s ft_write.s
C_LIST		= main.c

# Source files
ASM_SOURCES = $(addprefix $(SOURCESPATH), $(ASM_LIST))
C_SOURCES = $(addprefix $(SOURCESPATH), $(C_LIST))

# Object files
ASM_OBJECTS	= $(ASM_SOURCES:.s=.o)
C_OBJECTS	= $(C_SOURCES:.c=.o)

# Etc
GREEN		= \033[0;32m
YELLOW		= \033[0;33m
RESET		= \033[0m
REMOVE		= rm -f


all: $(NAME)

# Creates the static library from assembly objects
$(NAME): $(ASM_OBJECTS)
	@$(AR) $(NAME) $(ASM_OBJECTS)
	@echo "$(GREEN)Biblioteca $(NAME) criada.$(RESET)"

# Compiles assembly files
%.o: %.s
	@$(ASM_COMPILE) $(ASM_FLAGS) $< -o $@
	@echo "$(GREEN)Compilado! $< -> $@$(RESET)"

# Test executable
test: $(NAME) $(C_OBJECTS)
	@$(C_COMPILE) $(C_FLAGS) $(C_OBJECTS) -L. -lasm -o teste_libasm
	@echo "$(GREEN)Executável de teste criado.$(RESET)"
	@echo "$(YELLOW)Rodando testes…$(RESET)"
	@./teste_libasm && rm -f teste_libasm

# Comparison executable
compare: $(NAME) compare.c
	@$(C_COMPILE) $(C_FLAGS) compare.c -L. -lasm -o teste_comparison
	@echo "$(GREEN)Executável de comparação criado.$(RESET)"
	@./teste_comparison && rm -f teste_comparison

# Clean object files
clean:
	@$(REMOVE) $(ASM_OBJECTS) $(C_OBJECTS) teste_libasm
	@$(REMOVE) teste_write.txt teste_read.txt
	@echo "$(GREEN)Limpinho!$(RESET)"

# Clean everything including library
fclean: clean
	@$(REMOVE) $(NAME)
	@echo "$(GREEN)Limpíssimo!$(RESET)"

# Rebuild everything
re: fclean all

# Bonus
bonus: all
	@echo "$(YELLOW)Não tenho, senhora…$(RESET)"

# Rules
.PHONY: all clean fclean re test bonus
