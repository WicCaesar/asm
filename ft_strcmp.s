global ft_strcmp			; compares two strings

section .text

ft_strcmp:
.loop:
	movzx eax, byte [rdi]	; movzx copies the current byte of each string and
	movzx edx, byte [rsi]	; also clears the upper bits of the register (xor)
	cmp eax, edx			; compares the current bytes of both strings
	jne .different			; if they're not equal, jumps to the different label
	test eax, eax			; checks if we've reached the null-terminating byte
; test checks if value is 0 without affecting the flags for the next comparison
	je .equal				; if the first string is over, so is the second
	inc rdi					; otherwise, moves to the next byte
	inc rsi
	jmp .loop				; and restarts the loop

.different:
	sub eax, edx			; the different bytes are still here, so we subtract
; the result is now stored in eax, which is the default return register
	ret						; returns the difference to the caller

.equal:
	xor eax, eax			; clears the register with 0
	ret						; returns 0 because the strings match

section .note.GNU-stack noalloc noexec nowrite progbits
