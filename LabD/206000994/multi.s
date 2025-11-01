section .bss
    result_sum: resw 128
    buffer_input: resb 600
    input_number1: resw 128
    input_number2: resw 128

section .data

    print_format db "%04x", 0
    newline db 10, 0
    input_flag db "-I", 0
    random_flag db "-R", 0

    lfsr_state dw 0xACE1
    lfsr_mask dw 0xB400

    x_struct:    
        dw 5
    x_num: dw 0x00aa, 0x0001, 0x0002, 0x0044, 0x004f

    y_struct:    
        dw 6
    y_num: dw 0x00aa, 0x0001, 0x0002, 0x0003, 0x0044, 0x004f


section .text
    global main
    extern printf, strcmp, fgets, stdin, malloc, strlen

main:
    push ebp
    mov ebp, esp
    cmp dword [ebp+8], 1
    jle use_defaults
    mov ebx, [ebp+12]
    mov ebx, [ebx+4]
    push ebx
    push input_flag
    call strcmp
    add esp, 8
    cmp eax, 0
    je handle_input
    push ebx
    push random_flag
    call strcmp
    add esp, 8
    cmp eax, 0
    je handle_random

use_defaults:
    lea eax, [x_struct]
    push eax
    call display_multi
    add esp, 4
    lea eax, [y_struct]
    push eax
    call display_multi
    add esp, 4
    push dword y_struct
    push dword x_struct
    call add_multis
    add esp, 8
    push eax
    call display_multi
    add esp, 4
    jmp end_program

handle_input:
    push dword [stdin]
    push 600
    push buffer_input
    call fgets
    add esp, 12
    
    push buffer_input
    push input_number1
    call parse_input
    add esp, 8
    push dword [stdin]
    push 600
    
    push buffer_input
    call fgets
    add esp, 12
    push buffer_input
    
    push input_number2
    call parse_input
    add esp, 8
    push input_number1
    call display_multi
    add esp, 4
    
    push input_number2
    call display_multi
    add esp, 4
    push input_number2
    push input_number1
    call add_multis
    add esp, 8
    
    push eax
    call display_multi
    add esp, 4
    jmp end_program

handle_random:
    push input_number1
    call generate_random_number
    add esp, 4
    
    push input_number2
    call generate_random_number
    add esp, 4
    push input_number1
    call display_multi
    add esp, 4
    
    push input_number2
    call display_multi
    add esp, 4
    push input_number2
    push input_number1
    call add_multis
    
    add esp, 8
    push eax
    call display_multi
    add esp, 4

end_program:
    mov esp, ebp
    pop ebp
    xor eax, eax
    ret

display_multi:
    push ebp
    mov ebp, esp
    push ebx
    push esi
    
    push edi
    mov esi, [ebp+8]
    movzx ecx, word [esi]
    add esi, 2
    
    mov ebx, ecx
    shl ebx, 1
    add ebx, esi
    sub ebx, 2
print_loop:
    test ecx, ecx
    jz print_finish
    movzx eax, word [ebx]
    push ecx
    
    push eax
    push print_format
    call printf
    add esp, 8
    
    pop ecx
    sub ebx, 2
    dec ecx
    jmp print_loop
print_finish:
    push newline
    call printf
    add esp, 4
    pop edi
    
    pop esi
    pop ebx
    mov esp, ebp
    pop ebp
    ret

add_multis:
    push ebp
    mov ebp, esp
    push ebx
    push esi
    
    push edi
    mov esi, [ebp+8]
    mov edi, [ebp+12]
    
    movzx ecx, word [esi]
    movzx edx, word [edi]
    mov ebx, ecx
    cmp ebx, edx
    cmovl ebx, edx
    
    inc ebx
    mov word [result_sum], bx
    xor ebx, ebx
    mov edx, 1
add_loop:
    xor eax, eax
    xor ebx, ebx
    cmp edx, ecx
    jg add_second_only
    
    mov ax, word [esi + edx*2]
    add ebx, eax
add_second_only:
    cmp edx, [edi]
    jg store_result
    mov ax, word [edi + edx*2]
    add ebx, eax
store_result:
    mov word [result_sum + edx*2], bx
    shr ebx, 16
    inc edx
    
    movzx eax, word [result_sum]
    cmp edx, eax
    jl add_loop
finish_addition:
    lea eax, [result_sum]
    pop edi
    pop esi
    pop ebx
    mov esp, ebp
    
    pop ebp
    ret

parse_input:
    push ebp
    mov ebp, esp
    push ebx
    push esi
    
    push edi
    mov edi, [ebp+8]
    mov esi, [ebp+12]
    xor ecx, ecx
count_loop:
    movzx eax, byte [esi+ecx]
    cmp al, 10
    je count_done
    inc ecx
    
    jmp count_loop
count_done:
    mov eax, ecx
    add eax, 3
    shr eax, 2
    mov word [edi], ax
    add edi, 2
    
    mov edx, ecx
    dec edx
    xor ecx, ecx
convert_loop:
    test edx, edx
    js done_conversion
    movzx eax, byte [esi+edx]
    sub al, '0'
    cmp al, 9
    
    jbe digit1
    or al, 0x20
    sub al, ('a' - '0' - 10)
digit1:
    dec edx
    js store_last
    movzx ebx, byte [esi+edx]
    sub bl, '0'
    cmp bl, 9
    
    jbe digit2
    or bl, 0x20
    sub bl, ('a' - '0' - 10)
digit2:
    shl bl, 4
    or al, bl
    mov [edi+ecx], al
    
    inc ecx
    dec edx
    jmp convert_loop
store_last:
    mov [edi+ecx], al
done_conversion:
    pop edi
    pop esi
    pop ebx
    mov esp, ebp
    pop ebp
    ret

convert_hex_char:
    cmp al, '0'
    jl invalid_char
    cmp al, '9'
    jle is_digit
    
    cmp al, 'A'
    jl check_lowercase
    cmp al, 'F'
    jle is_upper

check_lowercase:
    cmp al, 'a'
    jl invalid_char
    cmp al, 'f'
    jle is_lower
    jmp invalid_char

is_digit:
    sub al, '0'
    ret

is_upper:
    sub al, 'A'
    add al, 10
    ret

is_lower:
    sub al, 'a'
    add al, 10
    ret

invalid_char:
    xor al, al
    ret

lfsr_next:
    push ebp
    mov ebp, esp
    push ebx
    mov ax, [lfsr_state]
    mov bx, ax
    and bx, [lfsr_mask]
    mov dx, bx
    xor dx, dx
parity_loop:
    test bx, 1
    jz no_increment
    inc dl
no_increment:
    shr bx, 1
    cmp bx, 0
    jne parity_loop
    test dl, 1
    jz no_msb_set
    or ax, 0x8000
no_msb_set:
    shr ax, 1
    mov [lfsr_state], ax
    pop ebx
    mov esp, ebp
    pop ebp
    ret

generate_random_number:
    push ebp
    mov ebp, esp
    push ebx
    push esi
    push edi
    mov edi, [ebp+8]
    call lfsr_next
    mov bl, al
    test bl, bl
    jnz valid_size
    mov bl, 1
valid_size:
    movzx eax, bl
    mov word [edi], ax
    add edi, 2
    mov ecx, eax
generate_loop:
    call lfsr_next
    mov [edi], ax
    add edi, 2
    loop generate_loop
done_pr:
    pop edi
    pop esi
    pop ebx
    mov esp, ebp
    pop ebp
    ret
