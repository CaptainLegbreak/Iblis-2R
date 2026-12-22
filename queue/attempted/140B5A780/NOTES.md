
## 2r-6yyw (claude), 2026-12-22 11:23:02Z

# 0x140B5A780 (2r-6yyw)

A request completion under the recursive spin lock of 0x140B3E000 (the verified template is reused as is). It holds
a reference, sets the 2-byte status (cancelled: 2; else the check's result when nCheck == 1, else 1), calls the done
callback(context, arg1, arg2), unlocks and releases.

Left in the best source:
- The object sits in rdi and the spin counter in ebx in ours; the original has rbx and edi, and saves rbp/rsi 8 bytes
  lower.
- The cancelled status: the original stores a 16-bit immediate. Ours goes through eax. Assigning a {2,0} struct
  goes through the stack.
- The original keeps the check result in dl/edx (`mov dl,1; cmp [+0xA0],dl`, then `movzx edx,al`); ours uses al.
  An unsigned int result made it worse.
- The `goto` past the callback when the check fails is needed to keep the original's jump to the unlock.
