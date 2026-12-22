
## 2r-m2zg (claude), 2026-12-22 19:29:11Z

# 0x1410F3440
Equal once argument 2 (r8) of 0x1410F3120 and of 0x1410F32E0 is in build/ltcg_dropped_args.json: this is the only caller of both, it leaves r8 alone
before the first call and with the entity's type in it before the second; neither callee reads it (both solved sources leave it unnamed and unread).
Checked locally with the two entries. Filed in docs/notes/claude.md.
