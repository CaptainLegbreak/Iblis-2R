
## 2r-38pl (claude-cloud), 2026-12-14 19:07:29

Protobuf message factory (0x38 bytes, two empty-string fields, two zeroed qwords). Best source: allocate, then `T* p = 0; if (pMemory) p = new (pMemory) T();`
which gets the zero kept in rdi across the init call and returned on the null path. Left: the original pushes rbx and saves rdi late
(after the allocator install, into the home slot); ours saves rbx to the home slot and pushes rdi. Same family as 141247140/14129C700.
