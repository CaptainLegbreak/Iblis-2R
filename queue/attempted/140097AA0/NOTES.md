
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 06:27:25Z

# 0x140097AA0 (lane 4, 2r-l4k9)

RapidJSON Stack<CrtAllocator>::Expand<Level> with count folded to 1 (its argument is in build/ltcg_dropped_args.json). best.cpp reuses the verified Expand<char> unit (0x140097640) and adds an explicit specialization whose body uses sizeof(Level) * 1. 199 vs 205 bytes: the game computes the stack size twice (top - base + 0x10 for the new size, and top - base again for Resize); ours shares one subtraction. The <char> instance shares it too, so the second subtraction probably comes from LTCG folding the count after the common-subexpression pass. Tried: the size written as top + 16 - base, 16 + size, and size then += 16.
