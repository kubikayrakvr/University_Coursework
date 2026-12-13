mystack		SEGMENT PARA STACK 'yigin'
			DW 20 DUP(?)
mystack		ENDS
mydata		SEGMENT PARA 'veri'
a			DB 3
b			DB 3
c			DB 3
tip			DB 2
mydata		ENDS
mycode 		SEGMENT PARA 'kod'
			ASSUME CS:mycode, DS:mydata, SS:mystack
ANA			PROC FAR
			PUSH DS
			XOR AX, AX
			PUSH AX
			MOV AX, mydata
			MOV DS, AX
			
			MOV AL, a
			MOV BL, b
			MOV CH, c
			CMP AL, BL
			JE L1
			CMP AL, CH
			JE L7
			CMP BL, CH
			JE L7
			MOV tip, 3
			JMP L7
L1:			CMP AL, CH
			JNE L7
			MOV tip, 1
L7:			RETF

ANA			ENDP
mycode		ENDS
			END ANA