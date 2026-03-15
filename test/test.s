.global _start
_start:
    MOV R0, #10      @ a = 10
    MOV R1, #3       @ b = 3
    ADD R2, R0, R1   @ c = a + b
    SUB R3, R0, R1   @ d = a - b
    CMP R2, #13      @ if c == 13
    MOVEQ R3, #0     @ d = 0
    B .              @ boucle infinie