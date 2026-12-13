`timescale 1ns/1ps
module tb_q3;
    reg clk;
    reg reset;

    top dut(.clk(clk), .reset(reset));

    wire [31:0] alu_res_signed = dut.ALUResult;
    wire [31:0] write_data_signed = dut.WriteData;
    reg [63:0] inst_name;

    always @(*) begin
        case(dut.Instr[6:0])
            7'b0000011: begin
                if (dut.Instr[14:12] == 3'b001) inst_name = "LH    ";
                else                           inst_name = "LW    ";
            end
            7'b0100011: inst_name = "SW    ";
            7'b0110011: inst_name = "R-TYPE";
            7'b1100011: inst_name = "BEQ   ";
            7'b1101111: inst_name = "JAL   ";
            7'b0010011: begin
                if (dut.Instr[14:12] == 3'b101 && dut.Instr[30] == 1'b1) 
                    inst_name = "SRAI  ";
                else 
                    inst_name = "I-ALU ";
            end
            default:    inst_name = "UNKNWN";
        endcase
    end

    initial begin
        $dumpfile("q3_wave.vcd"); 
        $dumpvars(0, tb_q3);
        
        $display("==========================================================================");
        $display("Time | Inst Name | Result (Hex) | WriteData (Hex) | MemWr | Zero");
        $display("==========================================================================");
        
        $monitor("%4d | %s | %h | %h | %b | %b", 
                 $time, inst_name, alu_res_signed, write_data_signed, dut.MemWrite, dut.dp.Zero);
        
        clk = 0;
        reset = 1;
        #10 reset = 0;
        #140; 
        $finish;
    end

    always #5 clk = ~clk;
endmodule