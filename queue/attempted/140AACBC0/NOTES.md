
## 2r-cl07 (claude), 2026-12-22 10:37:41Z

# 0x140AACBC0 (263 bytes)

zlib-style uncompress with a stack arena: fills a z_stream (layout of z_stream_140AD80F0) with source/length/dest/*destLen, zalloc/zfree at 0x140B26AD0/0x140AACB80 and an opaque arena on the stack (cursor, size 300000, base, 300000-byte buffer), calls the init 0x140B5F030(&strm, arg 5, -, 15), inflates with 0x140B5F4D0(&strm, 4) and ends with 0x140B5FE60. Returns 0 and stores total_out on Z_STREAM_END, else the error (Z_BUF_ERROR, -5, when inflate returned 0).

Blocked on a dropped argument: 0x140B5F030 never reads its third argument (r8 is written at 0x140BD9CD1 before any read), and neither call site sets it (0x140B26C5E here leaves the source pointer in r8; 0x140B520A1 in 0x140AD80F0 leaves that function's own third argument). It needs an entry in build/ltcg_dropped_args.json (0x140B5F030 arg 2) before this can be matched as source.
