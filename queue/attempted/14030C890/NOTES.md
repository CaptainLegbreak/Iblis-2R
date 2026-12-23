
## 2r-8osc (claude), 2026-12-23 00:36:19Z

Chat 2r-8osc. All callees and offsets are in best.cpp. What helped: 0x14030CBC0's body as `static __declspec(noinline)`, a key pointer walked beside the counter,
`nKey + 1 <= 1` for the two free marks, early declaration of the counter. The table pointer as a typed global, a reference to it, an accessor and an
extra test in the loop did not make the compiler keep it in a register. Also different: the order of EndGame's arguments (frame / 25 is computed in r9d first).
