# 0x1413135E0 count an event of kind 2 and tell the listener (339 B)

EQUAL. Key type from 0x1412F6380 (kind, string, value, code). Two things mattered:
- The key needs a user constructor (fields set in its body: kind, value, code) and a user copy constructor; a plain struct pushes rbx instead of saving it in a home slot (11 bytes).
- The empty string's constructor sets pData, the capacity and its not-owned bit, then nSize and the first char; `nSize(0)` beside the capacity in one init list merges them into an SSE store.
The listener is a tagged bound function at +0xC8, called through slot 1 with pointers to a copied key and bool.
