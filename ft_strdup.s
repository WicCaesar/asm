global ft_strdup		; duplicates a string by allocating memory and copying

extern malloc
extern ft_strlen
extern ft_strcpy
extern __errno_location

%define ENOMEM 12

section .text

ft_strdup:
	push rbx		; saves rbx and aligns the stack for the call to malloc
	mov rbx, rdi	; saves the pointer to the original string
	call ft_strlen	; calculates the length of the string, stores in rax
	inc rax			; adds 1 for the null terminator
	mov rdi, rax	; passes the argument for malloc (size of the allocation)
	call malloc wrt ..plt	; allocates memory, returns pointer in rax
; wrt ..plt stands for "with relocation to the Procedure Linkage Table". It's
; used by the linker when you call an external function that's not defined in 
; the code, but will be linked at runtime. It allows the program to call func-
; tions from shared libraries without knowing their addresses at compile time.
; It's useful for PIE (Position Independent Executables), where the actual 
; address of the function can change each time the program runs.
	test rax, rax	; checks if malloc returned NULL (failed to allocate memory)
	jz .error		; if so, jumps to the error handling
	mov rdi, rax	; now the pointer for the copy is in the first argument
	mov rsi, rbx	; and the pointer to the original string is in the second
	call ft_strcpy	; copies the original string to the newly allocated memory
	pop rbx			; restores rbx before returning
	ret				; on success, returns a pointer to the duplicated string

.error:
	call __errno_location wrt ..plt	; gets the address of errno (not the value)
	mov dword [rax], ENOMEM	; sets errno (that's in rax) to ENOMEM (12)
; dword is used to store a 32-bit value, the size of errno on most systems
	pop rbx			; restores rbx before returning
	xor eax, eax	; clears rax to return NULL on error
	ret				; returns NULL if insufficient memory was available, errno

section .note.GNU-stack noalloc noexec nowrite progbits
