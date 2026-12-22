
## 2r-7a4c (claude), 2026-12-22 12:50:20Z

# 0x14070D720 notes

Reads a wave from JSON: amplitude (float, kept when missing), period and timeOffset (seconds as float, 0 when missing) stored as int64 nanoseconds (value * 1e9f). Uses the JsonValue/JsonIterator model from 0x140621580.

Closest try (best.cpp) gets the shape and size within 5 bytes. The original keeps the reloaded JSON object pointer in r9 across the amplitude store and across GetDouble (0x1400DC530), using it both for the end check and as the next FindMember argument; we reload it after each. That looks like LTCG side-effect knowledge of GetDouble; __declspec(noalias) on GetDouble did not change it. Also the End() sum is formed size-first in the original.
