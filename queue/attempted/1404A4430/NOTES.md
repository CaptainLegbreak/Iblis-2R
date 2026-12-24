
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 23:04:04

# 0x1404A4430 notes (lane 2r-l4k9)

Reads a length-prefixed record (2-byte length, payload, 4-byte tail) at an offset into a byte buffer and moves the offset on; at the end it empties the buffer and returns no record. Asserts with D2_ASSERT.
best.cpp is 169 bytes against 174 once the dropped rdx setups are removed: the first two asserts must be one (the original has two assert blocks). Left: the original moves the result pointer into r9 at entry and builds the record end in rdx; ours keeps the result in rdx. Tried computing the end first and returning the record by value.
