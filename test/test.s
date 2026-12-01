.global _start
_start:
    MOV R0, #42        @ valeur à stocker
    MOV R1, #0x100     @ adresse mémoire
    STR R0, [R1]       @ stocke 42 à l'adresse 0x100
    MOV R0, #0         @ reset R0
    LDR R0, [R1]       @ recharge depuis 0x100
    B .
