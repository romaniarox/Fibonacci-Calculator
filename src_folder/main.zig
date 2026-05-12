const std = @import("std");
const allocator = std.heap.page_allocator;

export fn calculateFibonacci(n: i32, buffer: [*]u8) callconv(.c) void {
    if (n < 1) {
        buffer[0] = 0;
        return;
    }

    var a = std.math.big.int.Managed.init(allocator) catch return;
    var b = std.math.big.int.Managed.init(allocator) catch return;
    var temp = std.math.big.int.Managed.init(allocator) catch return;
    defer a.deinit();
    defer b.deinit();
    defer temp.deinit();

    a.set(0) catch return;
    b.set(1) catch return;

    var i: i32 = 1;
    var offset: usize = 0;
    const max_len: usize = 499990;

    while (i <= n) : (i += 1) {
        temp.copy(b.toConst()) catch return;
        b.add(&b, &a) catch return;
        a.copy(temp.toConst()) catch return;

        const num_str = a.toString(allocator, 10, .lower) catch "Err";
        defer allocator.free(num_str);

        if (offset + num_str.len >= max_len) break;
        
        @memcpy(buffer[offset..offset + num_str.len], num_str);
        offset += num_str.len;

        if (i < n) {
            if (offset + 2 >= max_len) break;
            buffer[offset] = ',';
            buffer[offset + 1] = ' ';
            offset += 2;
        }
    }
    buffer[offset] = 0;
}