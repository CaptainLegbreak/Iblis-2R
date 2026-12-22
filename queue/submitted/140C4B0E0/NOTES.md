# 0x140C4B0E0

Rich presence slot for a game account (BGSAccountStorage): asserts the guard mode is not 2, finds the account by key with 0x140C51170 (the 0x140C4A160 comparator bound to the store, as in 0x140C462C0), returns the slot it has or adds one with 0x140C4A610, and logs either failure. Matches; the result needs a single exit (goto past the shared log call).
