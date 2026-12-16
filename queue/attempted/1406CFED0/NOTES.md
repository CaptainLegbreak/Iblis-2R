
## 2r-cl1 (claude), 2026-12-11 18:45:32

1772 B D2R rewrite: palette files loaded through the archive interface (sub_1407B9990/sub_1407B9E10, vcalls +0x10/+0x18), a type-erased callable cleaned up with sub_14005F1C0, eight memcpy blocks into the palette tables, then sub_1406D06C0 and sub_140525020.

## 2r-l3a9 (claude), 2026-12-16 10:50:28

# 0x1406CFED0 PALETTE_LoadPaletteFiles — 2r-l3a9

Ours 1754 B vs 1772 B. best.cpp (= candidate.cpp, same distance 1018 as the earlier best but structurally closer)
matches everything from the prologue through the eight table copies and PALETTE_ApplyPaletteTables except the
remap loop, plus two small spots. Distance stays ~1018 only because the 18-byte size gap shifts everything after it.

## What made the big parts match (keep these)
- Archive fetched first into a local (`Archive* pArchive = sub_1407B9990();`), then
  `FileRef pFile = pArchive->Load(FileRequest(path), 0);` — the result is a temporary converted by an
  incref_nz ctor (weak-lock style), destroyed before the request temporary.
- Result read from the stack slot, not via rax, and no second null test: `0x1407B9E10` declared as
  `__declspec(noalias) void LoadInto(FileResult* pOut, const FileRequest&, int)` with an inline by-value `Load`
  wrapper (labelled non-original: LTCG knew the callee returns its result pointer / doesn't keep it).
- Frame size 0x3B0: FileResult is 24 bytes (third qword `pExtra`), and the request's callback slot is
  0x50 bytes (tagged pointer + 0x48 inline storage), so the request is 0x110 bytes ending at the cookie.
- FileRef ctor assigns pRef before pFile (original loads [rsp+0x30] first). gabStatesPalette copy is 0x8000.
- Red channel kept in a local (`nEntryRed`) so it lives in r12 across the sub_1406D06C0 call.
- Inlined GetClosestColor over `const tagPALETTEENTRY*` with `pPalette[i].peX`: pointer base lands on peGreen
  like the original (byte-pointer `+= 4` puts it on peBlue; Codex `i*4+k` is not strength-reduced at all).

## Remaining differences
1. Outer remap loop (+0x3CD..+0x4EC): original clamps each scaled channel right after computing it
   (`cmp r10d,edi; cmovg r10d,edi`, then `movzx ecx,r10b` at the call); ours sinks all three clamps after the
   truncation (`movzx` first, `cmovg` on the byte). Tried: ternary both ways, `if (n > 255) n = 255;`,
   unsigned char locals, template min returning const T& (worse), nested blue expression, noalias on
   sub_1406D06C0. None moved the clamps. Register roles also differ (orig: rbx=remap, rsi=redmap, r15=index,
   r14=count, r13=ptr, edi=255; inner: r9 ptr, ebx best, r10d dist, r11d i).
2. Inner loop: original loads green, blue, red (`[r9]`, `[r9+1]`, `[r9-1]`) and sums with `lea r8d,[rax+rcx]`;
   ours loads red first. Reordering the distance formula changed nothing.
3. Status check: original `mov eax,[rsi]; cmp eax,3` (volatile/atomic read?). `volatile int nStatus` or
   `__iso_volatile_load32` produce that load but reshuffle the whole register allocation (diff 95 -> 256 lines).
4. End: original weak decrement tests `lea ecx,[r14-1]; test ecx,ecx`, ours `cmp r14d,1`; original reloads
   `mov ecx,0x31` where ours derives it from the zeroed counter (`lea ecx,[r13+0x31]`).
Next ideas: a different D2R shape for the remap loop (e.g. channels clamped through a helper taking/returning
int, or the colour stored in a tagPALETTEENTRY local before the call); try the status as std::atomic-like
member with the loop fixed first, since the register shuffle may resolve together.
