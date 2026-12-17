
## 2r-mkh0 (esk), 2026-12-16 21:38:30

Paged128-entry packed16/16 lookup, column descriptor stride/count validation, copies16B record; invalid ID calls default factory141032140. Direct and reused input-ID scalar forms163/157B, same body for both targets. Original preserves attributeECX and packed valueR8, sentinelEAX; ours saves attributeRBX and uses ECX for packed value, creating push/pop and changed frame. Validation and row*stride copy suffix otherwise matches structurally. Primary CD0 also tested packed bitfield type165B (not repeated in EB0). Strong scalar source retained; actual handle/column accessor context needed. 3 scratch compiler receipts. Guarded documented original image; recovered pages excluded.
