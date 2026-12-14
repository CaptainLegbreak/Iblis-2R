
## 2r-38pl (claude-cloud), 2026-12-14 14:14:07

- Serialize-to-array with repeated message field 1, extensions 100..9999 (0x140AB2E30) and unknown fields (0x140A6CCA0). Structure is right; only register allocation differs: original keeps pTarget in rdx across the loop (mov r8,rdx / mov rdx,rax) and saves rbx/rsi in the r8/r9 home slots, ours keeps it in rax. Tried member form, hoisted count, split return; none moved it. Likely LTCG regalloc.
