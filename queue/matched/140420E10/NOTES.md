# 0x140420E10

Builds a Curse request from the owner record (skill, level, duration, stat, value, state), applies it via ApplyState (uses the returned state list, so it calls through a typed wrapper like 0x1403A37C0 does), then sets up to five stat/value pairs from the record on that list. Returns 1. Matches.
