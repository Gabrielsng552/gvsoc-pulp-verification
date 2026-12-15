module dummy_ip (
    input  wire        pclk,
    input  wire        presetn,
    input  wire        psel,
    input  wire        penable,
    input  wire        pwrite,
    input  wire [31:0] paddr,
    input  wire [31:0] pwdata,
    output reg  [31:0] prdata,
    output wire        pready
);

    reg [31:0] reg_value;

    assign pready = 1'b1; // Slave selalu siap tanpa wait-state

    // Simpan data saat fase ACCESS transaksi WRITE
    always @(posedge pclk or negedge presetn) begin
        if (!presetn) begin
            reg_value <= 32'h00000000;
        end else if (psel && penable && pwrite && (paddr[7:0] == 8'h00)) begin
            reg_value <= pwdata;
        end
    end

    // Keluarkan data register saat transaksi READ
    always @(*) begin
        if (psel && !pwrite && (paddr[7:0] == 8'h00)) begin
            prdata = reg_value;
        end else begin
            prdata = 32'h00000000;
        end
    end

endmodule
