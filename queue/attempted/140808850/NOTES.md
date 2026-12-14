
## 2r-8hy5 (claude), 2026-12-14 17:02:42

# 0x140808850
Mersenne-twister span fill: stride 4 goes to the bulk fill sub_140816DF0(this+8, &{data,count}); otherwise each dword
gets a raw state word (twist via sub_1408088E0 at index 624). Logic and instruction order match candidate.cpp, but the
original keeps r8/r9/r11 live across the call to sub_1408088E0 (LTCG knows that callee leaves them alone), so it needs
no callee-saved registers; a normal compile must save rbx/rsi/rdi. Not reproducible without LTCG register info.
