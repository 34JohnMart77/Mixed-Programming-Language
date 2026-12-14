.model small
.stack 100h

.data
prompt  db 'Enter a number (0-8): $'
result  db 0Dh, 0Ah, 'Factorial = $'
invalid db 0Dh, 0Ah, 'Invalid input!$'

.code
main proc
    mov ax, @data
    mov ds, ax

    lea dx, prompt
    mov ah, 09h
    int 21h

    mov ah, 01h            ; read one char into AL
    int 21h
    cmp al, '0'
    jb  bad
    cmp al, '8'
    ja  bad

    sub al, '0'            ; ASCII -> number
    xor ah, ah
    call factorial         ; in: AX = n, out: AX = n!

    push ax                ; save result (INT 21h clobbers AL)
    lea dx, result
    mov ah, 09h
    int 21h
    pop ax
    call print_num
    jmp done

bad:
    lea dx, invalid
    mov ah, 09h
    int 21h

done:
    mov ax, 4C00h
    int 21h
main endp

; factorial(n): recursive, AX = n in, AX = n! out
factorial proc
    cmp ax, 1
    jbe base
    push ax                ; save n
    dec ax
    call factorial         ; AX = (n-1)!
    pop bx                 ; BX = n
    mul bx                 ; AX = n * (n-1)!
    ret
base:
    mov ax, 1
    ret
factorial endp

; print_num: prints unsigned AX in decimal
print_num proc
    push ax
    push bx
    push cx
    push dx
    xor cx, cx             ; digit counter
    mov bx, 10
next_digit:
    xor dx, dx
    div bx                 ; AX = quotient, DX = remainder
    push dx                ; stack reverses the digits
    inc cx
    test ax, ax
    jnz next_digit
print_loop:
    pop dx
    add dl, '0'
    mov ah, 02h
    int 21h
    loop print_loop
    pop dx
    pop cx
    pop bx
    pop ax
    ret
print_num endp

end main