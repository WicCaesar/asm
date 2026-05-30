global ft_strlen			; calculates the length of a string, except for \0

section .text

ft_strlen:
	xor ecx, ecx			; efficiently clears the counter
;	mov rcx, 0				; does the same, but xor's more efficient

.loop:
	cmp byte [rdi + rcx], 0	; compares the current byte with null terminator
;	rdi is the default register for the first argument (the string pointer)
	je .done				; if equal to 0 (null terminator), we are done
	;	jz and je are aliases for the same instruction, jump if zero flag is set
;	je is used after a cmp instruction, because we're checking for equality
;	jz is used after a test, and, or arithmetic instruction, checking for zero
	inc rcx					; increments the counter (rcx++)
;	lea rcx, [rcx + 1]		; does the same, less efficient, but preserves flags
;	meaning we could do some other checks in the loop
	jmp .loop				; restarts the loop jumping to the head of the label

.done:
	mov rax, rcx			; moves the final count into rax (default return)
	ret						; returns the number of bytes to the caller

section .note.GNU-stack noalloc noexec nowrite progbits ; tells the linker this 
; stack is non-executable, prevents exploits on the stack
