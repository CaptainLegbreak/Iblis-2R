
## 2r-lanes0406-esk (esk), 2026-12-17 03:25:35

# 14051A070
Four compiles. PGO-normalized270 B/20 differences, solely XMM0/XMM1 swapped across18 zero-vector stores and two zero definitions. Raw274 uses standard guard transformation. Inferred typed global state15 aligned128-bit blocks then three32-byte records (untouched8/zero count8/zero vector16), native existing atexit thunk15B4450 registered by ordinary static initializer token. Untouched fields intentionally left unchanged. No invented destructor. Header setzero_si128 versus set_epi64x alternating zeros produce two nodes but firstfamilyXMM1/nativeXMM0. Swapping intrinsic spellings inert20; float-zero cast merges one node260 B worse; own intrin_type declarations rather than actual header inert20. Source state role beyond translation mapping93847 hint remains unpinned. Byte difference only not certified; unlike5793A0/62A0C0 code is not yet exact.
Original-image compatibility: guarded runner, originaldump88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c, recovered pages excluded. No flag or verifier changes, no game execution.
