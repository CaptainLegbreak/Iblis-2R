
## 2r-8hpw (claude), 2026-12-19 22:18:31

# 0x140639430: move an array of 0xA4-byte plain entries

The same template as 0x14057EC00 (see its notes): {pData, nSize, nCapacity:63, bNotOwned:1}; take over owned
storage, otherwise copy the entries (new storage when they don't fit or this array owns its storage).

Logic and instruction order agree; only register allocation differs. Original: pThis rsi, mask r14, source rbx,
count rbp, end rdi. Ours (best, v1 = the 14057EC00 shape with an inline AssignCopy member): pThis rbx, mask rbp,
source rdi, end r14, count rsi.
Tried: no helper (v3), an Append helper (worse: moves the zero into r8), the copy loop in its own inline function.
The 14057EC00 shape gets that function within an rsi/rdi swap, so the two likely share one missing detail.
