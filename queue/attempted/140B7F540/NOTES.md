
## 2r-8hy5 (claude), 2026-12-14 15:45:37

# 140B7F540 holder destroy

Shape is right: unbind the object (clear pfnRelease at +0x38, call sub_140B7F4D0), and only if the
pointer is still set do it again and clear it; then pop/free each entry and free the holder through
gpfn_141997548. 19 bytes differ, all registers: the original keeps the holder in rbx and a zero in
rdi (reusing rdi for the entry), ours the reverse. Register allocation.
