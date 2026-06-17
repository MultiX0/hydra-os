bits 32
global beep

beep:

    in  al, 0x61
    or  al, 3
    out 0x61, al

    mov al, 0xB6
    out 0x43, al
    
    mov bx,1193180
    mov edx,[esp+4]
    call mull

    mov ax, dx       ; 1193180 / 1000 Hz ≈ 1193
    out 0x42, al        ; low byte
    mov al, ah
    out 0x42, al        ; high byte
    ret
mull:
    sub bx,dx
    add dx,dx
    cmp bx, dx
    jge mull
    ret