
## 2r-uct3 (claude), 2026-12-12 22:54:52

# 0x140D5C960

Reads `entry->pInfo->nValue` when the handle's entry exists and its list is not empty. Best source (inline `IsEmpty()` as `pList ? pList->nCount == 0 : true`) gives every step, but the original reads `pHandle->pEntry` a second time after the emptiness test and keeps the bool in cl (60 B; ours keeps the entry in rcx, 57 B).

Tried: `!pList || ...`, if/return form, an accessor `Get()` on the handle (no reload), a nested `List::IsEmpty()`, separate ifs. None reloads the entry.
