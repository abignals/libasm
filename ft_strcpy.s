            global  ft_strcpy

            section .text
ft_strcpy:  xor rcx, rcx

.boucle:
            mov al, byte [rsi + rcx]
            mov byte [rdi + rcx], al
            cmp al, 0
            je .break
            inc rcx
            jmp .boucle

.break:     mov rax, rdi
            ret
            