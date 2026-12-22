
## 2r-oahk (claude), 2026-12-22 11:23:52Z

Verifies the server certificate: pinned certificates first (0x14143E200), then the system's (0x14143E4C0).
Needs a reviewed dropped-args entry: parameter 0 of 0x14143E200 (no call site sets rcx here; the callee only spills it to its home
slot and reuses the slot). Parameter 0 of 0x14143E4C0 is already proved. Until then the call's rcx setup can't be removed.
What fits: `tCerts = pSource ? F(...) : Certs()` with an inline move assignment (0x14143BAB0) and a declared copy and move constructor;
this gives the two separate temporaries at 0x50 and 0x38, the frame and the shared destructor call.
Left: the zero sits in ecx where the original has eax (so pSource goes to r10), and the certificate and the result have
rdi/rbx the other way round. Tried: constructor orders, aggregate init, result declared first, early return, && / || form, automut depth 1.
