
## 2r-cl07 (claude), 2026-12-22 10:32:15Z

# 0x1412C7610 (262 bytes)

WebSocket connection close step: copies the record's reason text (+0x178 -> +0x100) into the string at +0x200 (0x140069E00), sets the state to 1, deletes the record (Record_1412C8500 dtor, then the default allocator's Free), and when timed (+0x128) and the deadlines are not set yet (+0x260), reads the clock held at +0x228 (inline or tagged pointer) and sets +0x268/+0x270 to the delays at +0x250/+0x258 plus now.

candidate.cpp matches all but 18 bytes at the deadline stores: the original adds `[rsp+0x30]` from memory for each deadline and stores them in order; ours (time returned by value, by out pointer, or by reference) loads both delays first and stores the second deadline before the first. The start (reason first, then the string pointer, ternary length) is fixed.
