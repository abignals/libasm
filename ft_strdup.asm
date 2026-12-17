            extern ft_strlen
            extern malloc
            extern ft_strcpy
            global ft_strdup

            section .text
ft_strdup:  push rdi
            call ft_strlen
            inc rax
            mov rdi, rax
            call malloc wrt ..plt
            cmp rax, 0
            je .break
            mov rdi, rax
            pop rsi
            call ft_strcpy
            ret


.break:     pop r8
            ret