
## 2r-8hpw (claude), 2026-12-19 22:54:09

# 0x140E96040 notes

What it does (best.cpp has a full candidate): builds 8-byte sort keys {sortable float bits, item index} from a
float stream {const float* pData; unsigned nCount; unsigned nStride(bytes)}. Items are numbered nFirst + i*nStep
(nFirst in r9d, nStep the 5th argument). When the stream holds more floats than there are keys, the floats whose
mask byte is set are packed into the upper half of the key array and the function calls itself on them
(stride 4, an all-zero 16-byte mask). Otherwise: with stride 4, an SSE loop (aligned and unaligned copies, sign
mask 0x80000000 from .rdata, keys = (f | sign) ^ (f >> 31 arith), stored unpackhi at +0 and unpacklo at +0x10),
then a scalar loop the compiler unrolls by 4 with a union spill for the float bits.

The scalar loop and SSE loops match in shape. What differs:
- Frame and registers: the original pushes rsi/rdi/r14, sub rsp,0x60, reads nStep into r11d at the top, keeps
  nFirst in r14d, the mask pointer in r9, the union spill in its own slot at rsp+0x30, the zero mask at rsp+0x38
  (two separate qword stores of rax) and the packed stream at rsp+0x48. Ours saves rbx/rbp/rsi/rdi, sub rsp,0x50,
  reloads nStep from the stack in each branch, spills the union to a home slot and zeroes the mask with one xorps
  store.
- The packing loop copies with movss in the original (ours: mov eax); a const float* source did not change it.
- The alignment test: the original tests (src & 15) (computed before the stride check) and (dst & 15) with two
  branches and computes pEnd - 4 in each path; ours merges them into ((src | dst) & 15).
Tried: union at function scope or in the loop, mask declared before or after the stream, const float* vs char*.
