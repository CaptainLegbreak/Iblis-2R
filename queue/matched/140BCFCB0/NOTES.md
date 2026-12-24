# 0x140BCFCB0

Rich presence slot for a game account (BGSAccountStorage): asserts the guard mode is not 2, finds the account by key with 0x140BD5D30 (the 0x140BCED30 comparator bound to the store, as in 0x140BCAE90), returns the slot it has or adds one with 0x140BCF1E0, and logs either failure. Matches; the result needs a single exit (goto past the shared log call).
