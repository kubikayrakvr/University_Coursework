myds		SEGMENT PARA 'vvvv'
n			DW 10
dizi		DB 1, 2, 3, 4, 5, 6, 7, 8, 9, 10
sonuc		DB 0
myds		ENDS
myss		SEGMENT PARA STACK 'ssss'
			DW 12 DUP(?)
myss		ENDS
mycs		SEGMENT PARA 'kkkk'
			ASSUME CS:mycs, DS:myds, SS:myss
SIRALIMI	PROC FAR
			PUSH DS
			XOR AX, AX
			PUSH AX
			MOV AX, myds
			MOV DS, AX
			
			MOV BX, 0
			XOR SI, SI
			MOV CX, n
			DEC CX
JWHILE:		CMP BX, 0
			JNE JSON
			CMP SI, CX
			JAE JSIRALI
			MOV AL, dizi[SI]
			CMP AL, dizi[SI+1]
			JLE J1
			MOV BX, 1			; INC BX - ADD BX, 1 - SUB BX, -1
J1:			INC SI
			JMP JWHILE
JSIRALI:	MOV sonuc, 1
JSON:		RETF

SIRALIMI	ENDP
mycs		ENDS
			END SIRALIMI
