; ============================================================
; BLM3061 LAB 3 - Serada Sulama (reference solution for study)
; Altyordam, makro ve parametre aktarimi
;   CHECK_DRY     : register ile parametre aktarimi
;   BUILD_LIST    : kesim (DATA segment) uzerinden parametre aktarimi
;   FIND_PRIORITY : kesim + register uzerinden parametre aktarimi
;   LOAD_MEASUREMENT, SAVE_PRIORITY : makrolar
; ============================================================

; ---------- MAKROLAR (kullanilmadan ONCE tanimlanmali) ----------

; dizi[indis] konumundaki DD elemani DX:AX'e yukler.
; dizi  : DD tanimli dizinin adi
; indis : elemanin BYTE ofsetini tutan register (eleman no * 4)
LOAD_MEASUREMENT MACRO dizi, indis
        MOV AX, WORD PTR dizi[indis]      ; dusuk 16 bit
        MOV DX, WORD PTR dizi[indis+2]    ; yuksek 16 bit
ENDM

; BL -> bolgeDegisken (DB), DX:AX -> acikDegisken (DD)
SAVE_PRIORITY MACRO bolgeDegisken, acikDegisken
        MOV bolgeDegisken, BL
        MOV WORD PTR acikDegisken, AX
        MOV WORD PTR acikDegisken+2, DX
ENDM

; ---------- STACK ----------
myss    SEGMENT PARA STACK 'yigin'
        DW 32 DUP(?)
myss    ENDS

; ---------- DATA ----------
myds    SEGMENT PARA 'veri'
MOISTURE_LIST   DD 624180, 350000, 349999, 259657, 420915, 0, 1000000, 350000, 0
; Bos liste testi icin ustteki satiri yorum yapip alttakini acin:
;MOISTURE_LIST  DD 350000, 350000, 350000, 350000, 350000, 350000, 350000, 350000, 350000
MOISTURE_LIMIT  DD 350000
ZONE_LIST       DB 9 DUP(0)
DEFICIT_LIST    DD 9 DUP(0)
DRY_COUNT       DB 0
PRIORITY_ZONE   DB 0
MAX_DEFICIT     DD 0
myds    ENDS

; ---------- CODE ----------
mycs    SEGMENT PARA 'kod'
        ASSUME CS:mycs, DS:myds, SS:myss

ANA     PROC FAR
        PUSH DS                 ; DOS'a donus adresi (PSP segmenti)
        XOR AX, AX
        PUSH AX                 ; ofset 0 -> RETF ile INT 20h'a doner
        MOV AX, myds
        MOV DS, AX              ; DS'yi baslat

        CALL BUILD_LIST         ; listeyi olustur
        MOV CL, DRY_COUNT       ; kayit sayisi register ile
        CALL FIND_PRIORITY      ; BL = bolge, DX:AX = acik
        SAVE_PRIORITY PRIORITY_ZONE, MAX_DEFICIT

        NOP                     ; <-- BREAKPOINT buraya (sonuclari d ds:0 ile gor)
        RETF
ANA     ENDP

; ------------------------------------------------------------
; CHECK_DRY : Register ile parametre aktarimi
; Girdi : DX:AX = olculen nem, CX:BX = esik
; Cikti : DI = 1 (DX:AX < CX:BX ise), aksi halde DI = 0
; Degisen register'lar: DI, bayraklar
; ------------------------------------------------------------
CHECK_DRY PROC NEAR
        MOV DI, 0               ; varsayilan: kuru degil
        CMP DX, CX              ; once YUKSEK word'ler
        JA  CD_SON              ; nem > esik -> kuru degil
        JB  CD_KURU             ; nem < esik -> kuru
        CMP AX, BX              ; yuksekler esit -> DUSUK word'ler
        JAE CD_SON              ; esit veya buyuk -> kuru degil (350000 dahil degil)
CD_KURU:
        MOV DI, 1
CD_SON:
        RET
CHECK_DRY ENDP

; ------------------------------------------------------------
; BUILD_LIST : Kesim (DATA segment) uzerinden parametre aktarimi
; Okur  : MOISTURE_LIST, MOISTURE_LIMIT
; Yazar : ZONE_LIST, DEFICIT_LIST, DRY_COUNT
; Degisen register'lar: AX, BX, CX, DX, SI, DI, bayraklar
; ------------------------------------------------------------
BUILD_LIST PROC NEAR
        MOV DRY_COUNT, 0        ; her calismada 0'dan basla
        XOR SI, SI              ; SI = MOISTURE_LIST byte ofseti (indis*4)
BL_DONGU:
        LOAD_MEASUREMENT MOISTURE_LIST, SI      ; DX:AX = nem
        MOV BX, WORD PTR MOISTURE_LIMIT         ; CX:BX = esik
        MOV CX, WORD PTR MOISTURE_LIMIT+2
        CALL CHECK_DRY
        CMP DI, 0
        JE  BL_SONRAKI          ; kuru degil -> atla

        ; nem acigi = esik - nem  (32 bit: SUB + SBB)
        SUB BX, AX
        SBB CX, DX              ; CX:BX = nem acigi

        MOV AL, DRY_COUNT
        XOR AH, AH
        MOV DI, AX              ; DI = listedeki yeni kaydin indisi

        MOV AX, SI
        SHR AX, 1
        SHR AX, 1               ; AX = SI/4 = dizi indisi (0..8)
        INC AX                  ; bolge no = indis + 1
        MOV ZONE_LIST[DI], AL

        SHL DI, 1
        SHL DI, 1               ; DI = kayit indisi * 4 (DD ofseti)
        MOV WORD PTR DEFICIT_LIST[DI], BX
        MOV WORD PTR DEFICIT_LIST[DI+2], CX

        INC DRY_COUNT
BL_SONRAKI:
        ADD SI, 4               ; sonraki DD eleman
        CMP SI, 36              ; 9 eleman * 4 byte
        JB  BL_DONGU
        RET
BUILD_LIST ENDP

; ------------------------------------------------------------
; FIND_PRIORITY : Kesim + register uzerinden parametre aktarimi
; Girdi : CL = kayit sayisi; ZONE_LIST, DEFICIT_LIST (DATA segmentten)
; Cikti : BL = oncelikli bolge, DX:AX = en buyuk nem acigi
;         CL = 0 ise BL = 0, DX:AX = 0
; Degisen register'lar: AX, BX(BL), CX, DX, SI, DI, bayraklar
; ------------------------------------------------------------
FIND_PRIORITY PROC NEAR
        XOR BL, BL              ; max bolge = 0
        XOR AX, AX              ; max acik = 0 (DX:AX)
        XOR DX, DX
        XOR CH, CH              ; CX = CL (LOOP sayaci)
        JCXZ FP_SON             ; liste bos -> 0'larla don (LOOP'u 0 ile baslatma!)
        XOR SI, SI              ; ZONE_LIST indisi (DB -> +1)
        XOR DI, DI              ; DEFICIT_LIST ofseti (DD -> +4)
FP_DONGU:
        CMP DX, WORD PTR DEFICIT_LIST[DI+2]   ; once yuksek word
        JB  FP_GUNCELLE         ; mevcut max < eleman
        JA  FP_SONRAKI
        CMP AX, WORD PTR DEFICIT_LIST[DI]     ; sonra dusuk word
        JAE FP_SONRAKI          ; ESIT ise guncelleme YOK -> kucuk numarali bolge kalir
FP_GUNCELLE:
        MOV AX, WORD PTR DEFICIT_LIST[DI]
        MOV DX, WORD PTR DEFICIT_LIST[DI+2]
        MOV BL, ZONE_LIST[SI]
FP_SONRAKI:
        INC SI
        ADD DI, 4
        LOOP FP_DONGU
FP_SON:
        RET
FIND_PRIORITY ENDP

mycs    ENDS
        END ANA
