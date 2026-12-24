
## 2r-n5kt (claude), 2026-12-22 18:27:53Z

First draft, all calls and structures in place. Layout to reach: item id at rsp+50, the 16-byte reference at +58, the 0x120-byte
record at +70, then the packet copy and the 16-byte result sharing one slot above it (+190), then the cookie; ours puts the
packet and result below the record, and so has no rbp frame. The original also reads the packet's id back from the copy in
memory. No effect: scopes, a union, char arrays in the structs, memcpy, inline helpers.

## 2r-8osc (claude), 2026-12-24 02:01:29Z

# 0x140344850 (2r-8osc, 2026-12-23)

player and zero registers exchanged (rsi/rdi) and the socketable value tested through eax over a null path.

Layout solved: the 0x120-byte record must have 8-byte members, places by default constructor. With the item helpers without null tests the type is cached as in the original, but then the value test folds; an empty loop keeps one or the other. 28 to 32 differences.

## 2r-8osc (claude), 2026-12-24 02:47:38Z

# 0x140344850 (2r-8osc, 2026-12-24)

Byte-equal (597 bytes) with argument 2 of 0x1402E1A40 in the dropped table; source in docs/handoff/lane8osc/waiting/140344850.cpp. Submit once the entry is in.
