
## 2r-uct3 (claude), 2026-12-12 22:25:35

Clears a thread_local byte (TLS offset 0x138), calls slot 0x1415DC578 with &obj->x10, then tail-jumps through slot 0x1415DCA18 (the release half of the SRW lock pair) with &obj->x8. Shape suggests a condition-variable wake (slot 0x1415DC578, unconfirmed) followed by the unlock; I did not name either slot.
Two blockers: the original reads the TLS array at index 0 directly (no _tls_index load, an executable-wide optimization), and the TLS offset is a SECREL relocation, which match.py cannot compare yet. Park until SECREL support lands.
