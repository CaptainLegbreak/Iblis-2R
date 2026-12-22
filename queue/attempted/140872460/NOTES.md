
## 2r-7a4c (claude), 2026-12-22 05:05:19Z

# 140872460 (EnTT-style view query)

Not attempted beyond reading. It builds a view over registry+0x68 (0x1408B06A0), takes iterators through 0x1408B5B80, picks the smaller pool of two (the `cmp r8,rdx` / `[rbp+rcx*8+0x67]` candidate array), and on a hit maps the entity through a sparse page (bits 8..19 page, bits 0..7 slot) to a packed index and returns component +0x38[index]. All three callees are open, so the view and iterator layouts would be guesswork; better taken after 0x1408B06A0 and 0x1408B5B80 are matched.
