
## 2r-l5k9 (claude-cloud5), 2026-12-13 10:39:48

Same shape as 0x14063E500 (std::function-style manager: op 8 asks the type, op 4 fetches the target). This
shape has about 180 open copies (139 B, starting 0x1401B5020), so solving one unlocks the group by symbol
substitution. Best: same length, 10 bytes off; only rbx/rdi are swapped (original: zero and target in rbx,
handler in rdi). Tried here on top of the 0x14063E500 list: reversed comparison, unsigned type id, a union
qword for the first 8 bytes, char* target, late declaration of the target, an inline Handler::Call, a reference
parameter, a ternary.
