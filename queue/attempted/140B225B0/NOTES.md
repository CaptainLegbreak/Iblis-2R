
## 2r-cl07 (claude), 2026-12-22 13:16:30Z

# 0x140B225B0

Result: DIFF (389 vs 362). Path alias: copy the path view into a local 0x9A-buffer string (0x14005CEC0 reserve, memcpy, terminate); when it starts with the prefix at +0x90/+0x98 (view compare: memcmp over the shorter, then length difference as int), replace the prefix with the replacement at +0xB8/+0xC0 (0x1400B0D20) and return target(+0x88)->vtable[+0x28](&view of the string); else 0; free the string unless inline.
Remaining difference: the original reads the prefix length from memory at every use (four loads, including `cmp edi, [rbp+0x98]`), as if through an accessor inlined late; ours keeps it in registers and needs two more saved registers. Declaring the length volatile reproduces it to 363 bytes (probe only, not kept).
