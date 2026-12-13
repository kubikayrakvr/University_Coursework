# ============================================================================
# program.asm  -  Cift pozisyonlu (0,2,4,...,30) bitlerdeki 1'leri sayma
# Hedef mikro-mimari: Odev2Soru1 tek-cevrim RISC-V
# Kullanilan komutlar (yalnizca gerceklenen RV32I alt-kumesi):
#     lw, sw, add, addi, and, beq, jal
#   (slli/srli/lui/jalr/bne/sub KULLANILMADI)
#
# Bellek (testbench initial blogu ile yuklenir):
#     ARRAY -> word 0..19 (0x00..0x4C),  COUNT -> word 32..51 (0x80..0xCC)
#
# OPTIMIZE ALGORITMA (eleman basina ~ 10 + 5*COUNT cevrim):
#  1) Program basinda BIR KEZ 0x55555555 maskesi kurulur (kaydirma yok:
#     acc = acc*4 + 1 tekrari, *4 = iki kez 'add').
#  2) rem = V & 0x55555555  -> sadece cift-konum bitleri kalir.
#  3) Brian Kernighan: rem = rem & (rem-1) ile en dusuk set bit silinir;
#     dongu yalnizca SET BIT (=COUNT) kadar doner. rem-1 = 'addi rem,-1'.
# ============================================================================
# Etiket      Komut                 | Makine Kodu (hex) | Adres

        # x18 = ARRAY pointer (0x00), x19 = COUNT pointer (0x80)
        # x20 = i, x21 = N=20
        # x22 = M55 = 0x55555555 (cift-bit maskesi, program basinda BIR KEZ kurulur)
        # x5  = rem, x7 = rem-1, x28 = count
        # x24 = build sayaci j, x25 = 16
        addi x18, x0, 0         # 00000913   @0x00   ; ARRAY taban = 0
        addi x19, x0, 128       # 08000993   @0x04   ; COUNT taban = 0x80
        addi x20, x0, 0         # 00000A13   @0x08   ; i = 0
        addi x21, x0, 20        # 01400A93   @0x0C   ; N = 20
        # --- 0x55555555 maskesini kaydirma OLMADAN kur:  acc = acc*4 + 1 (16 kez) ---
        addi x22, x0, 0         # 00000B13   @0x10   ; M55 = 0
        addi x24, x0, 0         # 00000C13   @0x14   ; j = 0
        addi x25, x0, 16        # 01000C93   @0x18   ; 16 nibble
build:
        beq  x24, x25, mainloop # 019C0C63   @0x1C   ; 16 kez dondu mu?
        add  x22, x22, x22      # 016B0B33   @0x20   ; M55 *= 2  (add ile shift)
        add  x22, x22, x22      # 016B0B33   @0x24   ; M55 *= 2  -> M55 *= 4
        addi x22, x22, 1        # 001B0B13   @0x28   ; M55 += 1  -> ...0101 deseni
        addi x24, x24, 1        # 001C0C13   @0x2C   ; j++
        jal  x0,  build         # FEDFF06F   @0x30
mainloop:
        beq  x20, x21, halt     # 035A0C63   @0x34   ; i == N ? bitir
        lw   x5,  0(x18)        # 00092283   @0x38   ; V = ARRAY[i]
        and  x5,  x5, x22       # 0162F2B3   @0x3C   ; rem = V & 0x55555555  (yalnizca cift bitler)
        addi x28, x0, 0         # 00000E13   @0x40   ; count = 0
pop:
        beq  x5,  x0, store     # 00028A63   @0x44   ; rem==0 -> bitti (Kernighan dongusu set-bit kadar doner)
        addi x7,  x5, -1        # FFF28393   @0x48   ; t = rem - 1
        and  x5,  x5, x7        # 0072F2B3   @0x4C   ; rem = rem & (rem-1)  -> en dusuk set biti sil
        addi x28, x28, 1        # 001E0E13   @0x50   ; count++
        jal  x0,  pop           # FF1FF06F   @0x54
store:
        sw   x28, 0(x19)        # 01C9A023   @0x58   ; COUNT[i] = count
        addi x18, x18, 4        # 00490913   @0x5C   ; ARRAY ptr += 4
        addi x19, x19, 4        # 00498993   @0x60   ; COUNT ptr += 4
        addi x20, x20, 1        # 001A0A13   @0x64   ; i++
        jal  x0,  mainloop      # FCDFF06F   @0x68
halt:
        jal  x0,  halt          # 0000006F   @0x6C   ; dur
