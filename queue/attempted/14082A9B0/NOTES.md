
## 2r-7a4c (claude), 2026-12-22 09:04:49Z

# 14082A9B0 EnTT registry.emplace<Component>(entity)

Shape (best.cpp = f.cpp): pool = registry.Assure() (1405A6990); push a default Component (0x20 bytes) onto the vector at pool+0x38 (fast path in place, else 140838900 realloc-insert with the temp, then the temp's dtor: 14090D6F0 on its +0x18 pointer); sparse emplace 1405394F0(pool, entity); call each listener {fn, instance} at pool+0x50..0x58 with (instance, registry, entity); return &instances[sparse[(e>>8)&0xFFF][e&0xFF]].
Component layout from the stores: a 0x14-byte block (qword 0, dword 0, bytes 00 01 FF FF, byte 0; copied as 16 + 4 bytes), u16 at 0x14, owning pointer at 0x18.
Left: (1) the original's fast path stores the u16 and pointer as the known constant 0 (forwarded), ours reloads them from the temp; (2) pool/registry registers swapped (orig r14 = registry, rbp = pool). Needed: temp destroyed right after the push (scoped temp or prvalue), end pointer of the listener loop hoisted, realloc taking Component&&. A prvalue `Component()` value-initialises and zeroes the padding (worse).
