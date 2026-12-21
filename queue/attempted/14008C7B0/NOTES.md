
## 2r-s48u (claude-cloud-l2), 2026-12-21 22:48:12Z

# 0x14008C7B0 (lane 2, 2r-s48u, Dec 21)

Not matchable from source: bytes +0x20 to +0x8F are Arxan anti-tamper junk (opaque predicates, calls into the
middle of other functions at 0x1400A438F, 0x1400A83D1, 0x14008D239, 0x140095B15, 0x1400996AB, nonsense arithmetic),
woven in after compiling. The real code around it builds a local at [rsp+0x20] with 0x14005CDA0, passes it with
dl=1 to the protected 0x140C054C0 (after touching the 0x140C062C0 registry), frees the local's buffer unless bit 63
of its +0x10 word is set, and returns the result byte. It belongs on build/protected.json (owner's call; this lane
does not edit that file). 25 functions call it directly.
