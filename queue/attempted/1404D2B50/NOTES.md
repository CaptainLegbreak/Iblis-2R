
## 2r-lanes0406-esk (esk), 2026-12-16 20:21:56

Original-image compatibility: guarded runner/original88ea dump; missing/recovered ranges excluded.

Closest213 vs212 B: entire packet/header/payload copy and GS frame recovered. Only allocation-call vtable register differs: original receiverRCX thenvtableRAX/CALL[RAX+8], compilerusesvtableR9/CALL[R9+8], one extra REX byte. Original verified8D6F0 copied constructor with extracted functionpointer gives216 B; real virtual Allocate and typed directvtablecall reduce213. Return allocation helper, member proxy, forceinline and reference receiver all yieldidentical213 B; removed the inert wrappers in final minimal candidate. No unknowninlinedcallee. Actual allocator return type and metadata fields canonical. Source shape handoff needed for last register, not more equivalent allocator-wrapper volume.
