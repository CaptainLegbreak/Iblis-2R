
## 2r-8hy5 (claude), 2026-12-22 06:20:06Z

# 0x14143EBB0 (271 bytes): wide string buffer overflow(c), sibling of the verified 0x14143EA60 (SeekPos)

Logic is complete in the candidate: eof (0xFFFF) passes through; sync the text to what was written
(`pText[nWritten] = 0; nLength = nWritten` as in 0x14143EA60), reserve nLength + 1 through 0x140A2CEF0,
append c and a terminator, then reset the get area (mode & 8) and put area (mode & 0x10) on the text, or null
them. `(pPutPtr + 1) - pPutBase` gives the original's `add r9,2; sar r9,1`.

Remaining: scheduling/register choices in the tail. The original computes the get offset before the mode
test, restores rbx right after storing the new length and reloads the length from memory for egptr; ours sinks
the get offset into the branch and keeps the length in rbx. Tried plain stores per branch and SetG/SetP helpers.
