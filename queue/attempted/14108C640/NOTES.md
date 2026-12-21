
## 2r-8hy5 (claude), 2026-12-21 00:50:09

# 14108C640 (2r-8hy5)
out[i] = table->data[indices[i]] for i < count (uint32). The original's loop is unrolled by 4 with a remainder loop (PGO hot loop); our compiler keeps it rolled (38-42 bytes vs 217). Logic is in candidate.cpp.
