
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 02:52:32

# 0x14134EDB0 (hold a shared entry while telling the target)

best.cpp is 2 bytes short: only the weak-count test after `lock xadd [rbx+0xc], edi`. The original computes
`lea eax,[rdi-1]; test eax,eax` (decremented value against 0); ours folds it to `cmp edi,1`. The uses-count test
right before it does compile to the original's `cmp eax,1`. Tried: _InterlockedDecrement, ExchangeAdd(-1)-1, a
separate Decwref member, a plain long weak count cast to volatile. The tag test needs the byte read
(`*(unsigned char*)p & 1`) to get `test byte ptr [rdi],1`.
