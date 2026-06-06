bits 32
global switchRM
extern keyboard_get_char

switchRM:
	call keyboard_get_char
	mov byte [0x000B8000], al
	mov byte [0x000B8001], 0xAA
	jmp switchRM