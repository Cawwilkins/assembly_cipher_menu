; Christian A. Wilkins (cwilkin2@umbc.edu/va96371@umbc.edu)
; CMSC 313 Project 4
; Program stores an array of strings and lets the user
; encrypt and decrypt as needed

global enc_count
global main_arr
extern show_entries, read_entry, malloc, transform, decrypt_entry, free_prog

section .data
    options:    db      "Encryption menu options:", 10, "s - show current messages", 10, "r - read new message", 10, "e - encryption", 10, "d - decryption", 10, "enter option letter -> "
    len_ops:    equ     $-options
    main_arr:   times   10 dq 0
    original:   db      "This is the original message.", 0
    len_orig:   equ     $-original
    invalid_op: db      "Invalid option! Try again!", 10, 10
    len_inv:    equ     $-invalid_op
    goodbye:    db      "Goodbye!", 0
    len_bye:    equ     $-goodbye

section .bss
    user_char:  resb    16              ; space so thru_loop doesnt get corrupted
    thru_loop:  resb    1               ; for if we have encrypted all 10 strings, to keep decrypting all 10
    enc_count:  resb    1               ; for incrementing the encryption
    

section .text
global main

;subroutines

initialize_array:                           ; initialize each str of array to initial string
    xor     rcx, rcx
    xor     rbx, rbx
    xor     rax, rax
    mov     [enc_count], al                 ; set both enc_count and through loop to 0
    mov     [thru_loop], al
    xor     rax, rax
    mov     rbx, 10
    jmp     dyn_al_loop

    dyn_al_loop:
        mov     rdi, 100                    ; base number of bytes per str
        call    malloc                      
        mov     [main_arr + rcx*8], rax     ; store pointer in main_arr[rcx]

        ; Copy original into newly allocated memory
        mov     rsi, original
        mov     rdi, rax
        call    copy_entries

        inc     rcx
        cmp     rcx, 10
        jne     dyn_al_loop

        ret
    
copy_entries:                               ; copy each byte of original message to selected string
    copy_loop:
        mov     al, [rsi]
        mov     [rdi], al
        cmp     al, 0
        je      return
        inc     rsi
        inc     rdi
        jmp     copy_loop
    return:
        ret

menu_loop:
    main_loop:
        mov     rax, 1                      ; print menu options
        mov     rdi, 1
        mov     rsi, options
        mov     rdx, len_ops
        syscall

        mov     rax, 0                      ; taking in char
        mov     rdi, 0
        mov     rsi, user_char
        mov     rdx, 2                      ; char and newline
        syscall

        mov     al, byte [user_char]        ; mov user choice to al and clear user_choice
        mov     word [user_char], 0
        
        cmp     al, 'q'                     ; check if user choice is to quit
        je      exit
        cmp     al, 'Q'
        je      exit

        cmp     al, 's'                     ; check if user choice is to show
        je      show
        cmp     al, 'S'
        je      show

        cmp     al, 'r'                     ; check if user choice is to read
        je      read
        cmp     al, 'R'
        je      read

        cmp     al, 'e'                     ; check if user choice is to encrypt
        je      encrypt
        cmp     al, 'E'
        je      encrypt

        cmp     al, 'd'                     ; check if user choice is to decrypt
        je      decrypt
        cmp     al, 'D'
        je      decrypt

        mov     rax, 1                      ; print invalid option
        mov     rdi, 1
        mov     rsi, invalid_op
        mov     rdx, len_inv
        syscall

        xor     rax, rax

        jmp    main_loop                    ; continue loop

    ret

main:                                       ; initialize array and start loop
    call    initialize_array
    call    menu_loop
    jmp     exit

show:                                       ; show entries
    mov     rdi, main_arr
    call    show_entries
    xor     rdi, rdi
    call    menu_loop

read:                                       ; read new entry
    mov     rdi, main_arr
    call    read_entry
    xor     rdi, rdi
    call    menu_loop

encrypt:                                    ; encrypt at current encryption count index
    movzx   rbx, byte [enc_count]
    mov     rdi, [main_arr + rbx*8]
    mov     [enc_count], rbx
    call    transform
    movzx   rbx, byte [enc_count]
    inc     rbx
    cmp     rbx, 10
    je      reset_enc
    mov     [enc_count], rbx
    call    menu_loop

reset_enc:                                  ; reset enc_count
    xor     rbx, rbx
    mov     [enc_count], rbx
    mov     byte [thru_loop], 1
    call    menu_loop

decrypt:                                    ; decrypt
    xor     rbx, rbx
    mov     rdi, main_arr
    mov     rsi, [enc_count]
    movzx   rdx, byte [thru_loop]
    call    decrypt_entry
    call    menu_loop

exit:
    mov     rax, 1                          ; print goodbye
    mov     rdi, 1
    mov     rsi, goodbye
    mov     rdx, len_bye
    syscall

    mov     rdi, main_arr
    call    free_prog

    mov     rax, 60
    xor     rdi, rdi
    syscall
