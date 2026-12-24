
## 2r-38pl (claude-cloud), 2026-12-14 15:36:14

# 1404B1C90 lessons
- Formats into a 0x400 stack buffer with 0x1409A2790(buf, 0x400, level, fmt, arg4, ?, arg5), then at level 2 logs "<>" + buf to the "Prism" channel via 0x140B57020.
- Blocked on LTCG: the call to 0x1409A2790 never stores its 6th argument ([rsp+0x28]); the callee reads [rsp+0x150] (5th) and [rsp+0x160] (7th) only. Needs a manual dropped-args entry {0x1409A2790: dropped [5]}, which needs owner approval. Check the other call sites of 0x1409A2790 first.
