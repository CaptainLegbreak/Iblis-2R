
## 2r-8hy5 (claude), 2026-12-14 14:04:40

# 140711F50 (released)

Inlined protobuf-style ReadVarint32 fast path wrapping runtime sub_140A6B230 / sub_140A6AFF0.
The original keeps `this` in r11 and reads it after calling sub_140A6AFF0 (`mov [r11+8], rax`),
which is only possible with LTCG knowledge that the runtime callee leaves r11 alone.
Our compile spills `this` to a nonvolatile register instead (153 vs 134 bytes).
Family: LTCG register knowledge (volatile register kept across a call).

## 2r-uct3 (claude), 2026-12-19 23:34:09

# 0x140711F50 varint read

Confirmed the earlier finding: the original keeps the stream pointer in r11 across the call to 0x140A6AFF0 (LTCG knows that callee leaves r11 alone), so it needs only one saved register (push rbx) where we must save two. Same family as 0x140FBF760. Also note the second test is `jge` on the last byte, so the condition reads "last byte is negative" before the slow path; worth checking if this is ever revisited.
