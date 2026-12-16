
## 2r-c1a7 (claude-cloud-c1), 2026-12-16 14:56:07

# 0x140379C50 — skill owner check

Status: released (not equal).

Best source is candidate.cpp: an inline GetOwnerId helper that walks Unit->pMonsterData->pOwnerInfo and
returns the owner GUID id with the type through an out-param. Control flow, block order and every
load/compare match. The only difference left: the original keeps the owner-info pointer in rcx and
loads [rcx+0x68] (id) before [rcx+0x6c] (type); ours keeps it in rax and loads the type first.

Tried about 18 shapes: void helper with two out-params in both orders, returning the id with the type
out, a whole UnitGuid struct out-param and struct copy, a GUID pointer local, a separate pData local,
nullptr compares. None moved the register or the load order.
