
## 2r-5d28 (claude), 2026-12-12 22:35:50

# sub_141377FA0

Key = (u64)ids.high << 32 | ids.low, built in the home area, passed by address to sub_357F60, result handed to sub_356CD0 with the ids.
Ours is byte-equal except the last call: the original tail-calls sub_356CD0 even though the key's address escaped to the first call; we call and return. Tried a scoped key, a const& parameter, an inline Lookup taking the key by value, and a Key struct. Likely LTCG knows sub_357F60 doesn't keep the pointer.
