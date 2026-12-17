            global  ft_strcmp

            section .text
ft_strcmp:  xor rcx, rcx

.boucle:    movzx eax, byte [rdi + rcx]
            movzx edx, byte [rsi + rcx]
            cmp eax, edx
            jne .break
            cmp al, 0
            je .break
            inc rcx
            jmp .boucle

.break:     sub eax, edx
            ret