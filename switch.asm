bits 32
global switchRM
extern keyboard_get_char

switchRM:
	call keyboard_get_char
	jmp switchRM