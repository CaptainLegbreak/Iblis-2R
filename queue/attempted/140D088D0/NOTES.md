
## 2r-8hy5 (claude), 2026-12-14 01:01:23

# 0x140D088D0: key lookup with an out-pointer local, then a tail call to sub_140D08950

Logic matches (flag byte compared `!= 0`, lookup sub_14015A520(id, flag, key, &result), id 0x45, sound
sub_10F530, empty flag at 0x1AA). The original tail-jumps to sub_140D08950 although the out-pointer local (in rcx's
home slot) was passed by address; our compiler will not tail-call once the local's address has escaped, so it
duplicates the call and epilogue (136 bytes vs 118). Likely LTCG knowing the callee keeps no pointer. Tried
`return sub_...(...)`.
