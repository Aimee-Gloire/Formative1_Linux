global main
extern printf, scanf, exit

section .data
    menu_msg db 10, "==== ATM Menu ====", 10, \
              "1. Check Balance", 10, \
              "2. Deposit", 10, \
              "3. Withdraw", 10, \
              "4. Exit", 10, \
              "Choose option: ", 0
    bal_msg  db "Current Balance: %d", 10, 0
    dep_msg  db "Enter deposit amount: ", 0
    wit_msg  db "Enter withdrawal amount: ", 0
    nofunds  db "Insufficient funds!", 10, 0
    fmt_int  db "%d", 0

section .bss
    balance resd 1
    choice  resd 1
    amount  resd 1

section .text
main:
    ; ---- standard function prologue ----
    push rbp
    mov rbp, rsp
    and rsp, -16          ; align stack to 16-byte boundary

    mov dword [rel balance], 1000

menu:
    ; print menu
    lea rdi, [rel menu_msg]
    xor rax, rax
    call printf

    ; read choice
    lea rdi, [rel fmt_int]
    lea rsi, [rel choice]
    xor rax, rax
    call scanf

    mov eax, [rel choice]
    cmp eax, 1
    je check_balance
    cmp eax, 2
    je deposit
    cmp eax, 3
    je withdraw
    cmp eax, 4
    je exit_program
    jmp menu

check_balance:
    lea rdi, [rel bal_msg]
    mov esi, [rel balance]
    xor rax, rax
    call printf
    jmp menu

deposit:
    lea rdi, [rel dep_msg]
    xor rax, rax
    call printf

    lea rdi, [rel fmt_int]
    lea rsi, [rel amount]
    xor rax, rax
    call scanf

    mov eax, [rel balance]
    add eax, [rel amount]
    mov [rel balance], eax
    jmp check_balance

withdraw:
    lea rdi, [rel wit_msg]
    xor rax, rax
    call printf

    lea rdi, [rel fmt_int]
    lea rsi, [rel amount]
    xor rax, rax
    call scanf

    mov eax, [rel balance]
    cmp eax, [rel amount]
    jl insufficient
    sub eax, [rel amount]
    mov [rel balance], eax
    jmp check_balance

insufficient:
    lea rdi, [rel nofunds]
    xor rax, rax
    call printf
    jmp menu

exit_program:
    mov edi, 0
    call exit
