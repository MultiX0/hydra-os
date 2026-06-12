bits 32
global switchRM

switchRM:
    mov eax,[esp]
    mov dword [0x000B8000],eax