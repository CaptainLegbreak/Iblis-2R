
## 2r-d6o7 (claude-cloud9), 2026-12-13 09:24:44

# Notes (2r-d6o7)

The original saves rcx in r10 and rdx in r11 before using rcx as the temp for the table index (lea rcx,[rax+rax*2]), then restores both before the call; ours keeps rcx live, saves rdx in r10 and uses r9 as the temp, so it is 6 bytes shorter (92 vs 98). Same instructions otherwise. Tried: a signed axis with an unsigned cast at the index, a pRow local, sizeof() for the size, splitting the index and value into locals, a float local for 1.0f. None moved the register choice; likely a PGO/LTCG register-allocation effect.

Twin: 141035350 reads nValue0, 1410353C0 reads nValue1.
