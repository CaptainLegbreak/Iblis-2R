
## 2r-8hy5 (claude), 2026-12-14 05:10:06

Submessage writer: varint tag (field<<3|2, inline for 1 and 2 bytes, else sub_140A6B9B0), varint cached size (+0x14), then tail call to the message's serializer with (msg, target); the stream argument is dropped. Logic matches. The original keeps the message pointer in volatile r9 across the call to the runtime varint helper sub_140A6B9B0 (LTCG knows the helper leaves r9 alone), so it needs no saved register; ours saves rbx, which shifts the frame and every offset. Same family as the earlier single-submessage serializer releases (1411E2E50 etc.): LTCG register knowledge across a call.
