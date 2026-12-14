
## 2r-8hy5 (claude), 2026-12-14 16:49:56

# 0x14024D890
Byte-vector insert of [first,last) (twin of the submitted 140104BA0, but the tail is a memcpy too).
Logic is equal; ours is 144 vs 138 bytes: the original loads gap.pBegin into rcx then pEnd into rsi and uses rcx directly as
the memcpy dest; ours loads pEnd first and moves. Tried: pDest local, returned pointer, member by-value return.
