
## 2r-whbo (claude), 2026-12-13 07:42:49

Type-id accessor: a function-local static int (value 0x141F6D4F4, thread-safe guard 0x141F6D6FC) initialised once from the shared counter at 0x141F6C978, which it then increments; returns the id. Source: `static int s_nId = g_0000000141F6C978++; return s_nId;`.
Not reachable with the project flags. (1) The original reads the TLS block as `mov rcx,[gs:0x58]; mov rcx,[rcx]` (slot 0, no _tls_index load), which is what cl emits under /GA; a local test with /GA added to build/config.json (not committed) reproduces that part exactly. (2) Even with /GA, ours puts the guard's init path out of line (cmp; jg cold block) while the original falls through into it (cmp; jle skip), 2 bytes longer: probably link-time (LTCG) block layout. The image has about 935 functions with this TLS read, so the whole thread-safe-static family waits on /GA plus the layout.
