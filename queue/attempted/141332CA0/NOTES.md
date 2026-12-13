
## 2r-pty9 (claude), 2026-12-13 00:19:00

Status callback: if both ints of the status are zero, tail-calls vfunc 2 of the interface at service+0x30 with (ctx, userdata); otherwise vfunc 3 with (ctx, (code<<32)+detail, "Failed to set server setting"). Logic and string match; the register choice differs: the original keeps the status pointer in rax and loads the string address before the detail, ours keeps it in r9. Tried a by-value error struct, a long long or int code local and both addition orders.
