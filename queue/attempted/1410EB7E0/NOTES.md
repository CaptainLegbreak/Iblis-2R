
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 02:01:13Z

# 0x1410EB7E0 (lane 4, 2r-l4k9)

Callback registration: under the registry lock, takes the next id, moves the callback (0x14006B8F0 slot) into an entry, inserts it with 0x1410ECA30, destroys the moved-from entry slot, and returns a handle {vtable 0x1417BD5B0, registry, id}; an empty callback gets a handle with vtable 0x141798A38 only. 0x1410EF6F0 (registry at +0xD8) and 0x1410EF800 (+0x128) are the same code.

best.cpp is identical up to the handle stores; only their schedule differs. The original stores the id and registry into a stack copy, does movups into the result, then stores the vtable, and restores r14/rbp after all that; ours restores r14 first and stores the vtable before the movups. Tried: aggregate init, separate return locals, member-by-member stores (no movups, shorter), constructors taking the data by value/by reference with the vtable in the init list or the body, a volatile vtable store.
