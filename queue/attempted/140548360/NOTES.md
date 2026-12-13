
## 2r-whbo (claude), 2026-12-13 07:39:28

Type-id accessor: a function-local static int (value 0x141F6D330, thread-safe guard 0x141F6D334) initialised once from the shared counter at 0x141F6C978, which it then increments; returns the id. Source: `static int s_nId = g_0000000141F6C978++; return s_nId;`.
Not reachable with the project flags: the original reads the TLS block as `mov rcx,[gs:0x58]; mov rcx,[rcx]` (slot 0, no _tls_index load), which is what cl emits under /GA (optimize for an EXE: the TLS index is assumed 0). Ours loads _tls_index and indexes the slot array (9 bytes longer, and the guard test inverts). Same family as 0x140538C20 and its siblings. If the owner adds /GA (or a per-unit flag for it), this candidate should be retried as is.
