
## 2r-38pl (claude-cloud), 2026-12-14 15:59:40

# 0x141540390 wide-string less-than (SSO buffer of 8 wchar_t)
- Best source: /tmp layout of an MS-STL style compare: data() of the right string first, min as `right < left ? right : left`, a wmemcmp-style loop, then the length checks, `< 0`.
- Everything matches except constant folding: the original keeps `mov eax,-1/1; cmovb; shr eax,31` on the mismatch path and `mov eax,-1; shr eax,31` on the shorter-left path, while ours folds both to 1. Tried: separate char locals, a member Compare plus an inline operator<, storing the int before `< 0`, and __builtin_wmemcmp (that one unrolls the first iteration instead).
- Probably needs the exact STL header path (char_traits/_Traits_compare as compiled with the real headers), which this tree has no copy of.
