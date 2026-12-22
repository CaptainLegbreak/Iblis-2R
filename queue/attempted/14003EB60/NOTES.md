
## 2r-cl07 (claude), 2026-12-22 06:46:19Z

# 0x14003EB60 notes (2r-cl07, Dec 22)

Reflection field table: a thread-safe local static (TLS epoch check, _Init_thread_header/_footer) whose entries pair field names ("twinOffset", "tail", "left", "next", ... / "separation", ...) with type ids and offsets. This is the same family as 0x14003E240 and 0x14003EC80, released earlier: MSVC folds a local static initialised with constants into constant data, so no source form gives the guarded runtime stores the original has.
