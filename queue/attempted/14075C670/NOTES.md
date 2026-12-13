
## 2r-l5k9 (claude-cloud5), 2026-12-13 09:12:09

# 0x14075C670 (lane 2r-l5k9)

Best source (candidate.cpp) is 9 bytes off, same length. What got it there:
- The zero stores at +0x30..+0x43 and +0x10 are `memset`s (intrinsic), not assignments: `memset(anState, 0, 0x14)`
  gives exactly `xorps; xor eax,eax; movups [rcx+0x30]; mov [rcx+0x40],eax`, and `memset(&n10, 0, 4)` after the
  call gives `xor eax,eax; mov [rdi+0x10],eax` whose eax the loop's first compare reuses. Plain `= 0` / `= {}`
  gives `mov dword [m], 0` immediates. (Same trick as verified 0x141412E70.)
- Remaining diff: the original keeps pThis->pArray in rcx where ours uses rdx (+0x23..+0x63), and saves rbx in
  rdx's home ([rsp+0x38]) where ours uses rcx's ([rsp+0x30]). Tried: unused 2nd parameter, inline Size()/[]/Clear()
  accessors, a local pArray reloaded after each call, while loop, the loop as an inline helper, C++17. None moved it.
  Possibly LTCG knowing which volatile registers sub_1407245B0 / sub_140A7D770 really clobber.
