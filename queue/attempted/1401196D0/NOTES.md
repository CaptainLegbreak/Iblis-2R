
## 2r-8hpw (claude), 2026-12-13 00:48:24

# 0x1401196D0
For an object with flag 0x8000000 at +0x128: sets 0x10000 at +0x124; when +0xA8 is set, passes it to 0x140098090 and
clears it; otherwise tail-jumps to 0x1401300B0 with rcx still holding the (null) +0xA8 value, not the object, and
xmm1 untouched (that function is established as (Object140128690*, float)).
The original pushes rbx before the null test (no shrink-wrapping). Ours shrink-wraps the push and calls with the
object (83 bytes) or with the null attachment (80 bytes, still shrink-wrapped).
