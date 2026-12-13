
## 2r-7a4c (claude), 2026-12-13 07:49:01

# Notes

Type-id getter: a thread-safe function-local static set once from the global counter 0x141F6C978
(`static int s_nId = g_counter++; return s_nId;`). The source is right, but the original reads the
TLS block as `mov rcx,[rax]` (LTCG folded _tls_index to 0) while a per-unit compile loads _tls_index
(+9 bytes), and match.py cannot compare the SECREL guard read (docs/MATCHING_LESSONS, thread-safe
statics). Parked with this source for when SECREL/LTCG TLS is supported.
