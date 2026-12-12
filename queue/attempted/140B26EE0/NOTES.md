
## 2r-w2zu (claude), 2026-12-12 22:17:17

Copies *pValue to a local in rdx's home, calls 0x140B26D40(obj, &local); on 0 writes it back and returns 1, else returns 0.
Every byte matches except the frame: the original reserves sub rsp,0x30 (ours 0x20). Tried extra unused parameters and a dead local array; likely a fifth outgoing argument slot that whole-program optimization dropped.
