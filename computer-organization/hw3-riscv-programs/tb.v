`timescale 1ns/1ps
//==========================================================================
// tb.v  -  Cift pozisyonlu bit sayma testbench'i
//
//  * ARRAY (20 x 32-bit) veri bellegine DOGRUDAN testbench initial blogu ile
//    yuklenir (dut.dmem.RAM[0..19]).  Cekirdek (.v) dosyasina DOKUNULMAZ.
//        ARRAY  -> word 0..19   (adres 0x00 .. 0x4C)
//        COUNT  -> word 32..51  (adres 0x80 .. 0xCC)
//  * Sonuc COUNT dizisi GTKWave'de gorulebilsin diye dmem.RAM hucreleri
//    acikca $dumpvars ile dump edilir; ayrica WriteData/MemWrite/adres
//    sinyalleri de gozlemlenir (her sw aninda COUNT degeri bus'ta gorunur).
//==========================================================================
module tb_q1;
    reg clk;
    reg reset;

    top dut(.clk(clk), .reset(reset));

    // --- ham veri (ödevde verilen ARRAY) ---
    reg [31:0] ARRAY [0:19];
    integer i;
    integer cycle;          // reset sonrasi cevrim sayaci

    // --- COUNT ve ARRAY bellek hucrelerini GTKWave'de gorulebilir kilan
    //     isimli ayna (mirror) wire'lar.  $dumpvars(0,tb_q1) bunlari dumplar.
    wire [31:0] CNT0 =dut.dmem.RAM[32], CNT1 =dut.dmem.RAM[33], CNT2 =dut.dmem.RAM[34],
                CNT3 =dut.dmem.RAM[35], CNT4 =dut.dmem.RAM[36], CNT5 =dut.dmem.RAM[37],
                CNT6 =dut.dmem.RAM[38], CNT7 =dut.dmem.RAM[39], CNT8 =dut.dmem.RAM[40],
                CNT9 =dut.dmem.RAM[41], CNT10=dut.dmem.RAM[42], CNT11=dut.dmem.RAM[43],
                CNT12=dut.dmem.RAM[44], CNT13=dut.dmem.RAM[45], CNT14=dut.dmem.RAM[46],
                CNT15=dut.dmem.RAM[47], CNT16=dut.dmem.RAM[48], CNT17=dut.dmem.RAM[49],
                CNT18=dut.dmem.RAM[50], CNT19=dut.dmem.RAM[51];
    wire [31:0] ARR0 =dut.dmem.RAM[0],  ARR9 =dut.dmem.RAM[9],  ARR12=dut.dmem.RAM[12];

    // --- okunabilir komut adi (konsol logu icin) ---
    reg [63:0] inst_name;
    always @(*) begin
        case(dut.Instr[6:0])
            7'b0000011: inst_name = "LW    ";
            7'b0100011: inst_name = "SW    ";
            7'b0110011: inst_name = "R-TYPE";
            7'b1100011: inst_name = "BEQ   ";
            7'b1101111: inst_name = "JAL   ";
            7'b0010011: inst_name = "I-ALU ";
            default:    inst_name = "UNKNWN";
        endcase
    end

    initial begin
        ARRAY[0]=32'h00000000; ARRAY[1]=32'h00000001; ARRAY[2]=32'h00000200;
        ARRAY[3]=32'h00400000; ARRAY[4]=32'h80000000; ARRAY[5]=32'h51C06460;
        ARRAY[6]=32'hDEC287D9; ARRAY[7]=32'h6C896594; ARRAY[8]=32'h99999999;
        ARRAY[9]=32'hFFFFFFFF; ARRAY[10]=32'h7FFFFFFF; ARRAY[11]=32'hFFFFFFFE;
        ARRAY[12]=32'hC7B52169; ARRAY[13]=32'h8CEFF731; ARRAY[14]=32'hA550921E;
        ARRAY[15]=32'h0DB01F33; ARRAY[16]=32'h24BB7B48; ARRAY[17]=32'h98513914;
        ARRAY[18]=32'hCD76ED30; ARRAY[19]=32'hC0000003;

        // ARRAY'i veri bellegine yukle (word 0..19), COUNT bolgesini temizle
        for (i=0;i<20;i=i+1) dut.dmem.RAM[i]      = ARRAY[i];
        for (i=0;i<20;i=i+1) dut.dmem.RAM[32+i]   = 32'h00000000;

        // --- VCD ---
        $dumpfile("program.vcd");
        $dumpvars(0, tb_q1);   // ayna wire'lar (CNT0..CNT19, ARRx) dahil dumplanir

        $display("=================================================================");
        $display(" cyc | PC      | Inst   | ALUResult | WriteData | MemWr | Zero");
        $display("=================================================================");

        clk = 0; reset = 1; cycle = 0;
        #12 reset = 0;        // 1 cevrim reset
        // programin tamamlanmasi icin yeterli sure (toplam ~1016 cevrim * 10ns)
        #12000;
        $display("\n----- SONUC COUNT DIZISI (dmem.RAM[32..51]) -----");
        for (i=0;i<20;i=i+1)
            $display("  COUNT[%2d] (ARRAY=0x%08h) = %0d", i, ARRAY[i], dut.dmem.RAM[32+i]);
        $finish;
    end

    // cevrim sayaci + sw izleme
    always @(posedge clk) if (!reset) begin
        cycle <= cycle + 1;
        if (dut.MemWrite)
            $display(" %4d | %08h | %s | %08h | %08h |   %b   |  %b   <-- SW COUNT=%0d @adr0x%0h",
                     cycle, dut.PC, inst_name, dut.ALUResult, dut.WriteData,
                     dut.MemWrite, dut.dp.Zero, dut.WriteData, dut.ALUResult);
    end

    always #5 clk = ~clk;
endmodule
