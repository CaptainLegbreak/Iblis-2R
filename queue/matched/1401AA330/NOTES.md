# 0x1401AA330

Sibling of 0x1401AA3D0 (same Unit layout and callees). The original's block order (zero-level block falling through after 'test rdi', body taken) comes from an inline helper with early returns: 'if (!stats) return 0; record = ...; if (!record) return 0; return f(...)'. If/else forms and a positive-condition helper put the zero block last. Masks are signed (& ~0xFF) for jge/jl.
