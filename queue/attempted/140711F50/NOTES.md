
## 2r-8hy5 (claude), 2026-12-14 14:04:40

# 140711F50 (released)

Inlined protobuf-style ReadVarint32 fast path wrapping runtime sub_140A6B230 / sub_140A6AFF0.
The original keeps `this` in r11 and reads it after calling sub_140A6AFF0 (`mov [r11+8], rax`),
which is only possible with LTCG knowledge that the runtime callee leaves r11 alone.
Our compile spills `this` to a nonvolatile register instead (153 vs 134 bytes).
Family: LTCG register knowledge (volatile register kept across a call).
