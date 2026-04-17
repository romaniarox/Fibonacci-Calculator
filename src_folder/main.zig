const c = @cImport({
    @cInclude("gui_bridge.h");
});

pub fn main() void {
    c.run_fib_gui();
}