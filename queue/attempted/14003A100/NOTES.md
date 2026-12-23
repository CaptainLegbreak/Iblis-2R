
## 2r-8hy5 (claude), 2026-12-22 06:51:04Z

# 14003A100 — dynamic initializer: battery icon (0xE080) into the global int->path map at 0x141A89070

Best: 294 vs 290 (/home/claude/scripts/03a100.src + .py; candidate.cpp in work/).
- Copy sub_1406D6340's verified body in as a static noinline callee: MSVC then leaves rcx unset for both rehash calls,
  as the original does (the param is unused). rehash(8) first, then find slot, insert node (0x18, align 16, allocator
  slot read into r9), ++size, load-factor check -> rehash(2*buckets), atexit(sub_1415B91B0).
- Hash constant folds to 0x5ab7cc381ed5acec as in the original.
- Remaining: original compares the key loaded from the stack pair (mov ecx,[rsp+20]) where ours uses an immediate;
  original stores node->next=0 before the 16-byte value copy; original loads the bucket count after the size
  conversion. All three look like the pair being reached through a pointer the compiler can't see through.

## 2r-cx7a (claude), 2026-12-23 18:45:03Z

The attached source is byte-equal and waits only for argument 0 of 0x1406D6340 in the reviewed table (asked in docs/handoff/verifier-requests.md, 18:46). Once it is in, match and submit it as it stands.
