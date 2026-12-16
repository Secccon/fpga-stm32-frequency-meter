module REG4(CLK,D,Q);
input[3 :0] D;
input CLK;
output[3 :0]Q;
reg[3:0] Q;
always @ ( posedge CLK)

begin
Q <= D;
end
endmodule
