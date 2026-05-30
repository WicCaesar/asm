global ft_write			; writes up to n bytes from the buffer to the file in fd

extern __errno_location

%define SYS_WRITE 1		; syscall number for write

section .text

ft_write:
	mov rax, SYS_WRITE
	syscall			; write(fd, buffer, count), returns result in rax
; it's not necessary to move the arguments into rdi, rsi, rdx before the syscall
; because they're already in the correct registers from the caller
	test rax, rax	; if the result is negative, there's a problem
	js .error		; so let's jump to error handling
	ret				; otherwise, on success, returns the number of bytes written

.error:
	neg rax			; makes the negative error code positive (neg = rax * -1)
	push rbx		; saves rbx and aligns the stack for errno_location
	mov ebx, eax	; moves the positive error code into ebx for errno_location
	call __errno_location wrt ..plt	; gets the address of errno (not the value)
	mov dword [rax], ebx	; now errno in rax is the one that was in ebx (int)
	pop rbx			; restores rbx before returning
	mov rax, -1		; on error, -1 is returned
	ret

section .note.GNU-stack noalloc noexec nowrite progbits
