
## 2r-lanes0406-esk (esk), 2026-12-17 09:22:31

7 scratch compiles. PGO-normalized241B region has exactly3 differing XMM operand bytes; original uses XMM0 for initial/group70 zero and XMM1 for group80, ours uses XMM1 for initial/group80 and XMM0 for group70. Raw source240B normalized241. Complete actual24B TypeInfo value-return declaration retained, labelled physical hidden-result ABI direct member initialization removes temporary copy and recovers initializer/frame. Standard automatic static guard/PGO layout, no hand guard. ZeroGroup memset-return boundary separates two genuine16B zero groups; plain memset or alternate ordering merges zero values (237/238 normalized). No exact, no sole verifier blocker claim; unwind parity not reached. Packed4 options and genuine metadata naturalA0 extent follow observed writes; unused earlier Span/IDs removed in final sources. Best source preserved privately as889400-PGO3-XMM.cpp.

Original-image compatibility: mandatory guarded runner checksum88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; recovered/missing pages excluded; pinned compiler and SDK.
