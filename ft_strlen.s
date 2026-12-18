            global  ft_strlen

            section .text
ft_strlen:  xor rcx, rcx

.boucle:
            cmp byte [rdi + rcx], 0
            je .break
            inc rcx
            jmp .boucle

.break:     mov rax, rcx
            ret