module up_counter_tb;
reg clk;
reg rst;
wire [3:0] count;

up_counter uut (.clk(clk),.rst(rst),.count(count));


always #5 clk = ~clk;


initial
begin
$monitor ("Time=%t | Reset =%b | Count = %b ",$time,rst,count);
rst = 1; #10;
rst = 0; #200;
$finish;
end

initial begin
	$dumpfile("up_counter.vcd");
	$dumpvars();
	end

endmodule
