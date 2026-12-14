
## 2r-8hy5 (claude), 2026-12-14 11:35:05

# 0x14118E530
ByteSize of a message with one fixed32 field plus unknown fields; caches the size at +0x14 and returns it plus VarintSize32.
Logic matches. The original keeps `this` in r9 and the partial total in r8 across the call to sub_140A6CFB0 with no saved registers,
which needs LTCG knowledge that the callee leaves r8/r9 alone. Our build must save them in rbx/rdi. LTCG register knowledge.
