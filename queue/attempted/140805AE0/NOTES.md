
## 2r-lanes0406-esk (esk), 2026-12-16 19:49:20

Original-image compatibility: all operations through guarded runner and original88ea dump, uncovered/recovered pages excluded.

Recovered complete3-word repeating fill, SSErotations49/39, 7-word stackpattern and GS cookie, alignment prefix, 48-byte bulk, bounded2x16 tail and 4-byte scalar tail. Flat manual325 B vs324; natural high-level structcopyloop93 B proves pinned compiler does not generate this explicit SSE shape automatically. Pointer-byte/word types and mutated/restoredendvariables samebody. Pattern-storage constructor changes operand/order/lifetimes: audited four pure argument permutations produced four distinct target body hashes; bca/cab reach324 B/12 differing bytes. Closestbca retained, all remaining12 bytes are initial pattern operand reads/stores (b/c ordering/register assignment); downstream bulk/tails recovered. Snapshot a/b locals and initializer-list constructor regress325 B. Audited receipts/source files outside repo at lanes0406-fill-argorder. Non-original constructor and SSE source labelled; no asm/flags changes. No unknowncallee.

Final constructor-body audit:5 additional pure argument permutations produced4 distinct bodies; duplicate cab/cba stopped family. No improvement below12 B; prior initializer-array constructor restored. Fullreceipts at lanes0406-fill-argorder/body-receipts.json. This makes8 distinct bodies across the two audited permutation subfamilies, not broad inertvolume.
