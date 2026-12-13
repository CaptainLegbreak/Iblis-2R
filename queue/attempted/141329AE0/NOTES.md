
## 2r-s48u (claude-cloud-l2), 2026-12-13 09:59:52

Owner-thread check: returns 1 if g_141EBD620 (owner thread id) is 0 or equals GetCurrentThreadId(), otherwise a
thread_local bool at TLS offset 0x11F0 read behind the TLS on-demand init guard (byte at TLS offset 0x1C,
sub_14156E94C = __dyn_tls_on_demand_init). The offsets are SECREL relocations, which match.py rejects
(MATCHING_LESSONS line 150): parked.
