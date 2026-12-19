
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 22:23:44

# 0x141110C30 notes (lane 2r-l4k9)

Protobuf oneof setter for a 64-bit member (case 10); cases 11 to 13 hold strings that are freed first.
best.cpp has the same instructions and size except where rbx and rsi are saved: the original saves both right after
the case-10 test, before the switch; ours saves rsi only inside the string cases and rbx only around the character
free (MSVC shrink-wraps more tightly). Maybe a PGO or block-layout difference.
Tried: switch, if-chain, an inline clear helper, a delete expression.
