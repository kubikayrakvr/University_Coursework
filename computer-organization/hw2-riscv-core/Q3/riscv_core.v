module maindec(
    input  [6:0] op,
    output       RegWrite, ALUSrc, MemWrite, Branch, Jump,
    output [1:0] ResultSrc, ImmSrc, ALUOp
);
    reg [10:0] controls;
    assign {RegWrite, ImmSrc, ALUSrc, MemWrite, ResultSrc, Branch, ALUOp, Jump} = controls;

    always @(*) begin
        case(op)
            7'b0000011: controls = 11'b1_00_1_0_01_0_00_0; 
            7'b0100011: controls = 11'b0_01_1_1_00_0_00_0;
            7'b0110011: controls = 11'b1_00_0_0_00_0_10_0;
            7'b1100011: controls = 11'b0_10_0_0_00_1_01_0; 
            7'b0010011: controls = 11'b1_00_1_0_00_0_10_0;
            7'b1101111: controls = 11'b1_11_0_0_10_0_00_1;
            default:    controls = 11'b0_00_0_0_00_0_00_0;
        endcase
    end
endmodule

module aludec(
    input  [1:0] ALUOp,
    input  [2:0] funct3,
    input        op_5, funct7_5,
    output reg [2:0] ALUControl
);
    wire RtypeSub;
    assign RtypeSub = funct7_5 & op_5; 

    always @(*) begin
        case(ALUOp)
            2'b00: ALUControl = 3'b000; 
            2'b01: ALUControl = 3'b001; 
            2'b10: case(funct3)         
                       3'b000: if(RtypeSub) ALUControl = 3'b001; else ALUControl = 3'b000;
                       3'b010: ALUControl = 3'b101; 
                       3'b101: if(funct7_5) ALUControl = 3'b110; 
                       3'b110: ALUControl = 3'b011; 
                       3'b111: ALUControl = 3'b010; 
                       default: ALUControl = 3'bxxx;
                   endcase
            default: ALUControl = 3'bxxx;
        endcase
    end
endmodule

module controller(
    input  [6:0] op,
    input  [2:0] funct3,
    input        funct7_5, Zero,
    output       PCSrc, ResultSrc_0, ResultSrc_1, MemWrite, ALUSrc, RegWrite,
    output [1:0] ImmSrc,
    output [2:0] ALUControl
);
    wire [1:0] ALUOp, ResultSrc;
    wire Branch, Jump;

    maindec md(op, RegWrite, ALUSrc, MemWrite, Branch, Jump, ResultSrc, ImmSrc, ALUOp);
    aludec  ad(ALUOp, funct3, op[5], funct7_5, ALUControl);

    assign PCSrc = (Branch & Zero) | Jump;
    assign ResultSrc_0 = ResultSrc[0];
    assign ResultSrc_1 = ResultSrc[1];
endmodule

module alu(
    input  [31:0] a, b,
    input  [2:0]  alucontrol,
    output reg [31:0] result,
    output        zero
);
    always @(*) begin
        case(alucontrol)
            3'b000: result = a + b;
            3'b001: result = a - b;
            3'b010: result = a & b;
            3'b011: result = a | b;
            3'b101: result = ($signed(a) < $signed(b)) ? 32'b1 : 32'b0;
            3'b110: result = $signed(a) >>> b[4:0]; 
            default: result = 32'bx;
        endcase
    end
    assign zero = (result == 32'b0);
endmodule

module regfile(
    input         clk, we3,
    input  [4:0]  a1, a2, a3,
    input  [31:0] wd3,
    output [31:0] rd1, rd2
);
    reg [31:0] rf[31:0];
    integer i;
    initial begin for (i=0; i<32; i=i+1) rf[i] = 32'b0; end

    always @(posedge clk) if (we3 && a3 != 0) rf[a3] <= wd3;
    assign rd1 = (a1 != 0) ? rf[a1] : 0;
    assign rd2 = (a2 != 0) ? rf[a2] : 0;
endmodule

module extend(
    input  [31:7] instr,
    input  [1:0]  immsrc,
    output reg [31:0] immext
);
    always @(*) begin
        case(immsrc)
            2'b00: immext = {{20{instr[31]}}, instr[31:20]}; 
            2'b01: immext = {{20{instr[31]}}, instr[31:25], instr[11:7]}; 
            2'b10: immext = {{20{instr[31]}}, instr[7], instr[30:25], instr[11:8], 1'b0}; 
            2'b11: immext = {{12{instr[31]}}, instr[19:12], instr[20], instr[30:21], 1'b0}; 
            default: immext = 32'bx;
        endcase
    end
endmodule

module memformatter(
    input  [31:0] ReadData,
    input  [1:0]  AddressOffset,
    input  [2:0]  funct3,
    output reg [31:0] FormattedData
);
    wire [15:0] halfword;
    assign halfword = AddressOffset[1] ? ReadData[31:16] : ReadData[15:0];

    always @(*) begin
        case(funct3)
            3'b001: FormattedData = {{16{halfword[15]}}, halfword}; 
            3'b010: FormattedData = ReadData;                  
            default: FormattedData = ReadData;
        endcase
    end
endmodule

module imem(input [31:0] a, output [31:0] rd);
    reg [31:0] RAM[0:63];
    initial $readmemh("imem_q3.txt", RAM);
    assign rd = RAM[a[7:2]]; 
endmodule

module dmem(input clk, we, input [31:0] a, wd, output [31:0] rd);
    reg [31:0] RAM[0:63];
    assign rd = RAM[a[7:2]];
    always @(posedge clk) if (we) RAM[a[7:2]] <= wd;
endmodule

module top(input clk, reset);
    wire [31:0] PC, Instr, ReadData;
    wire        MemWrite;
    wire [31:0] ALUResult, WriteData;
    
    riscv_datapath dp(clk, reset, Instr, ReadData, PC, ALUResult, WriteData, MemWrite);
    imem imem(PC, Instr);
    dmem dmem(clk, MemWrite, ALUResult, WriteData, ReadData);
endmodule

module riscv_datapath(
    input         clk, reset,
    input  [31:0] Instr, ReadData,
    output [31:0] PC, ALUResult, WriteData,
    output        MemWrite
);
    wire       ALUSrc, RegWrite, Jump, Zero, PCSrc, ResultSrc_0, ResultSrc_1;
    wire [1:0] ImmSrc;
    wire [2:0] ALUControl;
    reg  [31:0] PC_reg;
    wire [31:0] PCNext, PCPlus4, PCTarget, ImmExt;
    wire [31:0] SrcA, SrcB, Result, FormattedMemData; 

    controller c(Instr[6:0], Instr[14:12], Instr[30], Zero, 
                 PCSrc, ResultSrc_0, ResultSrc_1, MemWrite, ALUSrc, RegWrite, ImmSrc, ALUControl);

    always @(posedge clk, posedge reset) 
        if (reset) PC_reg <= 32'b0; else PC_reg <= PCNext;
        
    assign PC = PC_reg;
    assign PCPlus4 = PC + 32'd4;
    assign PCTarget = PC + ImmExt;
    assign PCNext = PCSrc ? PCTarget : PCPlus4;

    regfile rf(clk, RegWrite, Instr[19:15], Instr[24:20], Instr[11:7], Result, SrcA, WriteData);
    
    extend ext(Instr[31:7], ImmSrc, ImmExt);
    
    assign SrcB = ALUSrc ? ImmExt : WriteData;
    alu alu(SrcA, SrcB, ALUControl, ALUResult, Zero);
    
    memformatter formatter(ReadData, ALUResult[1:0], Instr[14:12], FormattedMemData);

    assign Result = ResultSrc_1 ? PCPlus4 : (ResultSrc_0 ? FormattedMemData : ALUResult);
endmodule