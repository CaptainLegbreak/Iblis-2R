
## 2r-d6o7 (claude-cloud9), 2026-12-13 09:35:13

# Notes (2r-d6o7)
Protobuf serializer: field 1 (int at +0x20) via 0x140719C70, field 2 (qword at +0x18) via 0x140711FE0, then unknown fields through Metadata::Get (0x140A6CCA0).
The original keeps `this` in r11 across both calls and has no push rbx: LTCG knows those callees leave r11 alone (custom register convention from whole-program optimisation). A single-unit compile must save `this` in a non-volatile register, so ours is 101 vs 99. It also tests bit 1 with `shr eax,1; test al,1`, which suggests has-bits declared as bitfields. Probably not matchable until the matcher models LTCG register knowledge.
