global ft_read		; reads up to n bytes from the file in fd into the buffer

extern __errno_location

%define SYS_READ 0		; syscall number for read

section .text

ft_read:
	mov rax, SYS_READ
	syscall			; read(fd, buffer, count), returns result in rax
	test rax, rax	; if the result is negative, there's a problem
	js .error
	ret				; otherwise, on success, returns the number of bytes read

.error:
	neg rax			; makes the negative error code positive (neg = rax * -1)
	push rbx
	mov ebx, eax	; moves the positive error code into ebx for errno_location
	call __errno_location wrt ..plt	; gets the address of errno (not the value)
	mov dword [rax], ebx	; now errno in rax is the one that was in ebx (int)
	pop rbx			; restores rbx before returning
	mov rax, -1		; on error, -1 is returned
	ret

section .note.GNU-stack noalloc noexec nowrite progbits
