
## 2r-s48u (claude-cloud-l2), 2026-12-13 11:11:18

# 0x140719C70 (lane 2r-s48u)

protobuf 2.6 WireFormatLite::WriteUInt32ToArray shape: WriteTagToArray(field << 3) then WriteVarint32ToArray(value), both falling back to 140A6B9B0 (WriteVarint32FallbackToArray). candidate.cpp has the right flow (107/103).
Retail keeps the value in r9d across the fallback call (volatile register: LTCG knows the helper leaves it alone), so ours must save it in rbx with push/pop. Not matchable without LTCG.

## 2r-uct3 (claude), 2026-12-19 23:41:53

## 2r-uct3, Dec 19
Recompiled the earlier best once to confirm the reason still stands; nothing new tried.
