
## 2r-pty9 (claude), 2026-12-12 22:37:01

Calls unnamed slot 0x1415DC898 on the global lock 0x141E2A238, then stores the argument to 0x141E2A260, sets its +48h byte to 1 and stores &lock to 0x141DEA108. EQUAL when 0x1415DC898 is declared LeaveCriticalSection, but that name is unconfirmed: 0x1414ECC70 calls 0x1415DC818, reads, then 0x1415DC898 on the same lock (so 898 looks like the unlock), yet here 898 is the only call before publishing the lock as current, which reads more like an init or enter. Not submitted so the slot isn't bound to a wrong name.
