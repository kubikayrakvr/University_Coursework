<student-no> - Cift pozisyonlu (0,2,...,30) bitlerdeki 1'leri sayma  (Odev2Soru1)
==============================================================================
DOSYALAR
  program.asm            : Anotasyonlu assembly (her komut yaninda hex + adres)
  imem_q1.txt             : Program makine kodu (cekirdek $readmemh ile okur)
  riscv_core.v   : Tek-cevrim RISC-V cekirdegi (Odev2Soru1 - ISA DEGISMEDI)
  tb.v           : Testbench (ARRAY'i dmem.RAM'e yukler, COUNT'u dumplar)
  program.vcd            : GTKWave dalga formu ciktisi
  program_hex.txt            : Cevrim raporu + video linki

CALISTIRMA
  iverilog -g2012 -o sim_q1 riscv_core.v tb.v
  vvp sim_q1
  gtkwave program.vcd

ALGORITMA (optimize)
  1) Program basinda 0x55555555 maskesi BIR KEZ kurulur (kaydirma yok: acc*4+1).
  2) rem = V & 0x55555555 -> sadece cift-konum bitleri kalir.
  3) Brian Kernighan: rem = rem & (rem-1) ile en dusuk set bit silinir; dongu
     yalnizca set bit (=COUNT) kadar doner. -> eleman cevrimi = 10 + 5*COUNT.
  Kullanilan komutlar: lw, sw, add, addi, and, beq, jal (hepsi cekirdekte var).
  Toplam: 1016 cevrim (sade surum 4667 idi).

NOTLAR
  - Cekirdek .v dosyasina dokunulmadi. ARRAY, testbench initial blogunda
    dut.dmem.RAM[0..19] ile yuklenir. COUNT word 32..51 (0x80..0xCC).
  - GTKWave'de COUNT dizisi CNT0..CNT19 sinyallerinde gorulur.
