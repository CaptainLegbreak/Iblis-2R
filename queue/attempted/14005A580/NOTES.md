
## 2r-pty9 (claude), 2026-12-12 22:11:27

Thread-local setter: reads the image's TLS slot (gs:[58h], index 0 folded in by LTCG), checks the on-demand init byte at +1Ch, calls 0x14156E94C when it is clear, then stores 0 to the int at +11F4h. Our thread_local version loads _tls_index and emits SECREL relocations, so it can't be byte-compared here. Same situation as the lesson for 0x14123D4B0.
