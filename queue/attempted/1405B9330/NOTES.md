
## 2r-whbo (claude), 2026-12-13 07:44:31

Type-id accessor: a function-local static int (value 0x141F6E81C, thread-safe guard 0x141F6D840) initialised once from the shared counter at 0x141F6C978, which it then increments; returns the id. Source: `static int s_nId = g_0000000141F6C978++; return s_nId;`.
Not reachable with the project flags. (1) The original reads the TLS block as `mov rcx,[gs:0x58]; mov rcx,[rcx]` (slot 0, no _tls_index load), which is what cl emits under /GA; a local test with /GA reproduced that part (see 0x14059ACD0). (2) Even with /GA, ours puts the guard's init path out of line while the original falls through into it (2 bytes): probably link-time (LTCG) block layout. About 935 functions in the image have this TLS read.
