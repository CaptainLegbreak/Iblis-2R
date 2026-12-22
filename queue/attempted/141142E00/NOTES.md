
## 2r-cl07 (claude), 2026-12-22 06:43:00Z

# 0x141142E00 notes (2r-cl07, Dec 22)

underflow() of a FILE-backed read buffer: with no file it resets the read area to the buffer and returns -1. It leaves putback mode (get-begin at +0x5A) by restoring the saved read pointers from +0x60/+0x68 and returns the byte if any remain. On first use it sets up the read buffer: the heap buffer at +0x48 of size +0x50, allocated through the lazy default allocator with 16-byte alignment, or the one-char buffer at +0x58. It clears the write area, refills with _fread_nolock and returns the next byte, or resets and returns -1.

candidate.cpp has the same control flow and every block, but the original keeps the stores in source order (get area, then put area) and reloads get-begin and get-end from memory before the fread. Ours forwards the stored values and hoists the put-area stores, 10 bytes shorter. Direct member reads in the fread call, put stores through a pointer and volatile members did not give the reloads. The original probably wrote the setg/setp helpers through a different pointer type, or they came from another module.
