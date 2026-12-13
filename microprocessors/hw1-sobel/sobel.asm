.386
.model flat, C
.stack 4096
.code

; void __cdecl sobel_asm(int n, const short* input, short* output)
; Stack parameters: [ebp+8]=n, [ebp+12]=input, [ebp+16]=output
;
; Stack cercevesi (EBP'ye gore):
;   [ebp+16] = output  (short*, cikti dizisinin baslangic adresi)
;   [ebp+12] = input   (const short*, giris dizisinin baslangic adresi)
;   [ebp+8]  = n       (goruntu boyutu, n x n)
;   [ebp+4]  = donus adresi
;   [ebp]    = eski EBP
;   [ebp-4]  = row     (satir sayaci, yerel degisken)
;   [ebp-8]  = col     (sutun sayaci, yerel degisken)
;   [ebp-12] = |Gx|    (gecici yerel degisken)
;
; Registerlarin gorevleri:
;   EAX : indeks hesabi, ardindan Gx / Gy toplayicisi (akumulator)
;   EBX : once 2n (bir satirin bayt cinsinden uzunlugu), sonra komsu piksel icin gecici
;   ECX : ust satirdaki komsunun adresi  (&input[idx - n])
;   EDX : alt satirdaki komsunun adresi  (&input[idx + n])
;   ESI : merkez pikselin giris adresi   (&input[idx])
;   EDI : merkez pikselin cikti adresi   (&output[idx])
;
; Degisen registerlar: EAX, ECX, EDX
; EBX, ESI, EDI stack'e saklanir ve cikista geri yuklenir.
;
; Her piksel short (2 bayt) oldugu icin adres = taban + indeks * 2.

sobel_asm PROC
    push ebp
    mov  ebp, esp
    sub  esp, 12                    ; row, col ve |Gx| icin yer ac

    ; cdecl: EBX, ESI, EDI cagrilan fonksiyon tarafindan korunmali
    push ebx
    push esi
    push edi

    ; ---------------- Satir dongusu: for (row = 0; row < n; row++) ----------------
    mov  dword ptr [ebp-4], 0       ; row = 0
RowLoop:
    mov  eax, [ebp-4]
    cmp  eax, [ebp+8]               ; row < n ?
    jge  Finish

    ; ---------------- Sutun dongusu: for (col = 0; col < n; col++) ----------------
    mov  dword ptr [ebp-8], 0       ; col = 0
ColLoop:
    mov  eax, [ebp-8]
    cmp  eax, [ebp+8]               ; col < n ?
    jge  NextRow

    ; ---- Indeks ve adres hesabi: idx = row * n + col ----
    mov  eax, [ebp-4]               ; eax = row
    imul eax, dword ptr [ebp+8]     ; eax = row * n
    add  eax, [ebp-8]               ; eax = row * n + col = idx
    mov  esi, [ebp+12]              ; esi = input
    lea  esi, [esi + eax*2]         ; esi = &input[idx]  (short = 2 bayt)
    mov  edi, [ebp+16]              ; edi = output
    lea  edi, [edi + eax*2]         ; edi = &output[idx]

    ; ---- Sinir kontrolu: row==0, row==n-1, col==0 veya col==n-1 ise kopyala ----
    mov  edx, [ebp+8]
    dec  edx                        ; edx = n - 1
    cmp  dword ptr [ebp-4], 0
    je   CopyPixel
    cmp  [ebp-4], edx
    je   CopyPixel
    cmp  dword ptr [ebp-8], 0
    je   CopyPixel
    cmp  [ebp-8], edx
    je   CopyPixel

    ; ---- Ic piksel: ust ve alt satir adreslerini hazirla ----
    mov  ebx, [ebp+8]
    shl  ebx, 1                     ; ebx = 2n = bir satirin bayt uzunlugu
    mov  ecx, esi
    sub  ecx, ebx                   ; ecx = &input[idx - n]  (ust satir, orta sutun)
    mov  edx, esi
    add  edx, ebx                   ; edx = &input[idx + n]  (alt satir, orta sutun)
    ; Komsular:  [ecx-2] [ecx] [ecx+2]   -> ust-sol, ust, ust-sag
    ;            [esi-2] [esi] [esi+2]   -> sol,   merkez, sag
    ;            [edx-2] [edx] [edx+2]   -> alt-sol, alt, alt-sag
    ; MOVSX: 16 bitlik isaretli short degeri 32 bite isaret genisletmesiyle yukler.

    ; ---- Gx = (ust-sag - ust-sol) + 2*(sag - sol) + (alt-sag - alt-sol) ----
    movsx eax, word ptr [ecx+2]     ; eax  =  +1 * ust-sag
    movsx ebx, word ptr [ecx-2]
    sub   eax, ebx                  ; eax +=  -1 * ust-sol
    movsx ebx, word ptr [esi+2]
    shl   ebx, 1
    add   eax, ebx                  ; eax +=  +2 * sag
    movsx ebx, word ptr [esi-2]
    shl   ebx, 1
    sub   eax, ebx                  ; eax +=  -2 * sol
    movsx ebx, word ptr [edx+2]
    add   eax, ebx                  ; eax +=  +1 * alt-sag
    movsx ebx, word ptr [edx-2]
    sub   eax, ebx                  ; eax +=  -1 * alt-sol  -> eax = Gx

    ; |Gx|
    cmp  eax, 0
    jge  GxPositive
    neg  eax                        ; negatifse isaretini cevir
GxPositive:
    mov  [ebp-12], eax              ; |Gx| yerel degiskene kaydedilir

    ; ---- Gy = (alt-sol + 2*alt + alt-sag) - (ust-sol + 2*ust + ust-sag) ----
    movsx eax, word ptr [edx-2]     ; eax  =  +1 * alt-sol
    movsx ebx, word ptr [edx]
    shl   ebx, 1
    add   eax, ebx                  ; eax +=  +2 * alt
    movsx ebx, word ptr [edx+2]
    add   eax, ebx                  ; eax +=  +1 * alt-sag
    movsx ebx, word ptr [ecx-2]
    sub   eax, ebx                  ; eax +=  -1 * ust-sol
    movsx ebx, word ptr [ecx]
    shl   ebx, 1
    sub   eax, ebx                  ; eax +=  -2 * ust
    movsx ebx, word ptr [ecx+2]
    sub   eax, ebx                  ; eax +=  -1 * ust-sag  -> eax = Gy

    ; |Gy|
    cmp  eax, 0
    jge  GyPositive
    neg  eax
GyPositive:

    ; ---- |Gx| + |Gy| ve 255 ile sinirlandirma ----
    add  eax, [ebp-12]              ; eax = |Gx| + |Gy|
    cmp  eax, 255
    jle  StoreResult
    mov  eax, 255                   ; 255'ten buyukse 255 yap
StoreResult:
    mov  word ptr [edi], ax         ; output[idx] = sonuc (short)
    jmp  NextCol

CopyPixel:
    ; Sinir pikseli: girisi aynen ciktiya kopyala
    mov  ax, word ptr [esi]
    mov  word ptr [edi], ax

NextCol:
    inc  dword ptr [ebp-8]          ; col++
    jmp  ColLoop

NextRow:
    inc  dword ptr [ebp-4]          ; row++
    jmp  RowLoop

Finish:
    ; Korunan registerlari geri yukle (ters sirada)
    pop  edi
    pop  esi
    pop  ebx

    mov esp, ebp
    pop ebp
    ret
sobel_asm ENDP
END
