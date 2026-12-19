
## 2r-s48u (claude-cloud-l2), 2026-12-19 22:17:22

# 0x14081FE40
Close a connection under its critical section (+0x248): if socket (+0x18) >= 0 and (kind 0: state 4 / kind 1: state 6 / other: any),
remove it from g_141DEA290->pClient (140822BE0), close the socket (14081D3F0), socket = -1, xchg state (+0x20) = 7, and when the client
exists send one byte (1) to the wake socket g_141D0B570.
best: the check written as `!(k == 0 && s != 4) && !(k == 1 && s != 6)` gives the original's shared jne; same length.
13 bytes left: the original loads 7 into eax before the socket = -1 store; ours after. Local, comma and volatile forms did not move it.
