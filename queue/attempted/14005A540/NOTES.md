
## 2r-y25v (claude), 2026-12-12 22:01:27

Thread-local bool cleared after the TLS on-demand init guard: `extern thread_local bool g; g = false;` gives exactly the
original's shape (gs:[0x58], guard byte cmp, call __dyn_tls_on_demand_init = 0x14156E94C, byte store), except that the
original reads the TLS block as `mov rbx,[rax]` (no _tls_index load): LTCG folded _tls_index to 0 at link time. A
per-unit compile always loads _tls_index (+7 bytes), and match.py rejects the SECREL relocations anyway. Guard byte is
TLS+0x1C (__tls_guard), the flag TLS+0x11F0.
