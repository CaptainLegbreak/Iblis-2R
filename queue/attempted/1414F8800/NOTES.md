
## 2r-lym7 (claude), 2026-12-12 23:25:34

# 0x00000001414F8800
Clock "now": reads the system file time through the pointer at g_0000000141D1CA40, rebuilds it as a 64-bit value
(high half copied first) and writes (value - 116444736000000000) * 100, nanoseconds since 1970, to the returned slot.
Everything matches except the arithmetic: the original adds the constant then multiplies (`add rcx, [rsp+0x40]; imul rax, rcx, 0x64`);
every spelling tried here gets distributed by the compiler into `imul` then `add 0x5E6684F4B3960000`.
Tried: unsigned subtract, signed subtract into a local, signed `-=`, constant first, and 0xFE624E212AC18000 + value.
