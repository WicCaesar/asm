global ft_strcpy		; copies a string from source to destination

section .text

ft_strcpy:
	mov rax, rdi	; saves the destination pointer in rax for the return value

.loop:
	mov dl, byte [rsi]	; loads the current byte from the source string into dl
	mov byte [rdi], dl	; now copies that byte to the destination string
	inc rsi				; moves to the next byte in both strings
	inc rdi
	test dl, dl			; checks if the byte we just copied is \0
	jnz .loop			; if it's not \0, keeps copying
	ret					; returns a pointer to the destination string

section .note.GNU-stack noalloc noexec nowrite progbits
