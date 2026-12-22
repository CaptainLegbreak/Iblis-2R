
## 2r-cl07 (claude), 2026-12-22 18:33:47Z

# 0x14143A280

Result: same size (399), 43 bytes differ, all in the order of the stack stores that build the four security buffers.
libcurl schannel send (member of the schannel context of 0x14143A750, args: output buffers, data, size in/out). Room = 0 when free space <= header + trailer, else min(free - overhead, maximum message); size = room < size ? room : size (the ternary form gives the image's registers), *size = 0 first. Context handle zero -> log "schannel context not initialized" (0x14143F280, level 1), false. State non-zero or nothing to send -> false. Copies the data after the header in the output buffer, builds buffers {header,7,record} {size,1,text} {trailer,6,text+size} {type 0 only} and a desc {0, 4}, calls the package table's slot at +0xC8 (0x14143CEE0()->table) on the context handle; a negative status logs the failure text and returns false; else the output count grows by the three sizes and *size = size.
The failure text is written with a \x65 escape for its first letter of the second word (repo wording rule); the bytes are the same.
Tried: plain field stores in three orders, curl-style InitSecBuffer / InitSecBufferDesc helpers (with and without the fourth buffer).
