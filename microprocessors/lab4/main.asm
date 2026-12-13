;====================================================================
; DENEY 4 - 8255 ile Cizgi Izleyen Robot
; 8255 adresi: 200H (Mod 0, PA cikis, PB giris, PC cikis)
;
; Baglantilar:
;   8255 D0-D7 <- AD0-AD7 (cift banka), 8255 A0 <- A1, A1 <- A2
;   74154: A<-A9, B<-A3, C<-A4, D<-A5, E1<-A0, E2<-M/IO, Y1 -> 8255 CS
;   PORTA = 200H, PORTB = 202H, PORTC = 204H, KONTROL = 206H
;   PB0 <- LS, PB1 <- MS, PB2 <- RS   (kara cizgi = 1, ak zemin = 0)
;   PA0 -> IN1, PA1 -> IN2 (sol teker yonu)
;   PA2 -> IN3, PA3 -> IN4 (sag teker yonu)
;   PC0 -> ENA (sol teker PWM), PC1 -> ENB (sag teker PWM)
;
; Algoritma (PD kontrol):
;   Sensorlerden cizginin robota gore konumu (hata, e) bulunur:
;     LS        -> e = +2  (cizgi cok solda)
;     LS+MS     -> e = +1
;     MS        -> e =  0  (cizgi ortada)
;     MS+RS     -> e = -1
;     RS        -> e = -2  (cizgi cok sagda)
;     hicbiri   -> cizgi en son soldaysa +3, sagdaysa -3,
;                  ortadaysa 0 (bosluk: duz devam)
;   Duzeltme  u = KP*e + KD*(e - 16 periyot onceki e)
;   Sol teker = taban - u,  sag teker = taban + u  (PWM gorev cevrimi)
;   Taban hiz duzde TABAN, keskin virajda TABAN_V (virajda yavaslar).
;   Turev terimi robot cizgiye yaklasirken donusu azaltir ve
;   salinimi sondurur. Dar virajda ic teker en fazla GERI_MAX hizla
;   geri donebilir; dis teker hep ileri gider, robot geri donmez.
;====================================================================

PORTA   EQU 200H
PORTB   EQU 202H
PORTC   EQU 204H
KONTROL EQU 206H

CW      EQU 10000010B   ; Mod 0, PA cikis, PB giris, PC cikis

; Yon kodu (PORTA): IN4 IN3 IN2 IN1
; (Bu robotta sol teker IN2=1, sag teker IN3=1 iken ileri doner)
ILERI   EQU 00000110B   ; iki teker de ileri

; PWM ayarlari: bir periyot PERIYOT adim, her adim GECIKME dongu
PERIYOT EQU 20
GECIKME EQU 20
TABAN   EQU 10          ; duz giderken gorev cevrimi (%50)
TABAN_V EQU 6           ; keskin virajda gorev cevrimi (%30)
GERI_MAX EQU 3          ; ic tekerin en fazla geri donme hizi (%15)

; PD katsayilari
KP      EQU 4
KD      EQU 8

; Bellek (DS = 0, dahili RAM)
TAMPON  EQU 6000H       ; son 16 periyodun hata gecmisi
SON_E   EQU 6010H       ; cizginin en son goruldugu yerdeki hata
GECMIS  EQU 0FH         ; tampon boyu - 1 (16 periyot)

CODE    SEGMENT PUBLIC 'CODE'
        ASSUME CS:CODE

START:
        CLI
        XOR AX, AX
        MOV SS, AX              ; yigit: 0000:7000
        MOV SP, 7000H
        MOV DS, AX              ; degiskenler: 0000:6000

        MOV DI, TAMPON          ; hata gecmisini ve SON_E'yi sifirla
        MOV CX, 17
SIFIRLA:
        MOV BYTE PTR [DI], 0
        INC DI
        LOOP SIFIRLA
        XOR SI, SI              ; SI = tampon indeksi

        ; 1) 8255'in yapilandirilmasi
        MOV DX, KONTROL
        MOV AL, CW
        OUT DX, AL

        MOV DX, PORTA           ; iki teker de ileri
        MOV AL, ILERI
        OUT DX, AL

        MOV DX, PORTC           ; motorlar once kapali
        XOR AL, AL
        OUT DX, AL

ANA_DONGU:
        ; 2) Sensorlerin okunmasi: AL = 0000 0 RS MS LS
        MOV DX, PORTB
        IN  AL, DX
        AND AL, 07H

        ; 3) Sensor bilgisinden hata (e) degerinin bulunmasi
        CMP AL, 000B
        JE  KAYIP
        CMP AL, 001B
        JE  E_ARTI2
        CMP AL, 011B
        JE  E_ARTI1
        CMP AL, 110B
        JE  E_EKSI1
        CMP AL, 100B
        JE  E_EKSI2
        MOV AL, 0               ; 010, 111, 101: cizgi ortada
        JMP E_KAYDET
E_ARTI2:
        MOV AL, 2
        JMP E_KAYDET
E_ARTI1:
        MOV AL, 1
        JMP E_KAYDET
E_EKSI1:
        MOV AL, -1
        JMP E_KAYDET
E_EKSI2:
        MOV AL, -2
E_KAYDET:
        MOV BYTE PTR DS:[SON_E], AL   ; cizginin en son goruldugu yer
        JMP E_HAZIR

        ; 4) Cizgi gorulmuyor: en son ortadaysa bosluk vardir (duz git),
        ;    bir yandaysa cizgi o yanda kaldi (o yone sert don)
KAYIP:
        MOV AL, BYTE PTR DS:[SON_E]
        CMP AL, 0
        JE  E_HAZIR             ; bosluk: e = 0, duz devam
        JG  KAYIP_SOL
        MOV AL, -3
        JMP E_HAZIR
KAYIP_SOL:
        MOV AL, 3

E_HAZIR:
        ; Taban hiz: cizgi ortaya yakinsa hizli, uc sensorde veya
        ; kayipsa (|e| >= 2, keskin viraj) yavas
        MOV DL, TABAN
        CMP AL, 2
        JGE VIRAJ
        CMP AL, -2
        JG  HIZ_TAMAM
VIRAJ:
        MOV DL, TABAN_V
HIZ_TAMAM:

        ; Turev: d = e - (16 periyot onceki e)
        MOV AH, [SI+TAMPON]     ; eski e
        MOV [SI+TAMPON], AL     ; yeni e'yi tampona yaz
        INC SI
        AND SI, GECMIS
        MOV CH, AL
        SUB CH, AH              ; CH = d

        ; u = KP*e + KD*d
        MOV BL, KP
        IMUL BL                 ; AL = KP*e
        MOV CL, AL
        MOV AL, CH
        MOV BL, KD
        IMUL BL                 ; AL = KD*d
        ADD AL, CL              ; AL = u

        ; Teker hizlari: sol = taban - u, sag = taban + u (0..PERIYOT)
        MOV BL, DL
        SUB BL, AL
        MOV BH, DL
        ADD BH, AL

        ; Hiz sifirin altina inerse o teker yavasca geri doner
        ; (en fazla GERI_MAX): dar virajda daha kucuk donus yaricapi
        MOV AH, ILERI           ; AH = yon kodu
        CMP BL, 0
        JGE SOL_ALT_TAMAM
        NEG BL
        XOR AH, 00000011B       ; sol teker: IN2=0, IN1=1 (geri)
        CMP BL, GERI_MAX
        JLE SOL_UST_TAMAM
        MOV BL, GERI_MAX
        JMP SOL_UST_TAMAM
SOL_ALT_TAMAM:
        CMP BL, PERIYOT
        JLE SOL_UST_TAMAM
        MOV BL, PERIYOT
SOL_UST_TAMAM:
        CMP BH, 0
        JGE SAG_ALT_TAMAM
        NEG BH
        XOR AH, 00001100B       ; sag teker: IN3=0, IN4=1 (geri)
        CMP BH, GERI_MAX
        JLE SAG_UST_TAMAM
        MOV BH, GERI_MAX
        JMP SAG_UST_TAMAM
SAG_ALT_TAMAM:
        CMP BH, PERIYOT
        JLE SAG_UST_TAMAM
        MOV BH, PERIYOT
SAG_UST_TAMAM:
        MOV DX, PORTA           ; teker yonlerini yaz
        MOV AL, AH
        OUT DX, AL

        ; 5) Motorlarin PWM ile surulmesi (ENA = PC0, ENB = PC1)
        MOV DX, PORTC
        XOR CL, CL              ; CL = PWM adim sayaci
PWM_DONGU:
        XOR AL, AL
        CMP CL, BL              ; adim < sol duty ise ENA = 1
        JAE ENA_KAPALI
        OR  AL, 01H
ENA_KAPALI:
        CMP CL, BH              ; adim < sag duty ise ENB = 1
        JAE ENB_KAPALI
        OR  AL, 02H
ENB_KAPALI:
        OUT DX, AL

        MOV DI, GECIKME         ; bir PWM adimi kadar bekle
BEKLE:
        DEC DI
        JNZ BEKLE

        INC CL
        CMP CL, PERIYOT
        JB  PWM_DONGU

        ; 6) Sensorleri yeniden okumak icin basa don
        JMP ANA_DONGU

CODE    ENDS
        END START
