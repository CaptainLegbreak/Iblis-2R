
## 2r-mkh0 (esk), 2026-12-17 03:48:06

Native163; ordinary nullable placement construction164, nothrow class allocator construction164, explicit null-pointer variable + if placement161, unconditionalplacement153 removes null handling and is discarded. Native hoists shared zeroECX beforeTEST allocation pointer and uses RDXvtable, retaining allocationRAX through null arm MOV RAX,RCX. Ours164 uses RCXvtable, thenzeroECX, separate null zero and MOV EAX,ECX. Explicitnull161 changes livepointer toRDX and publishesvtable late. Retained honest class-specific noexcept/nothrow allocator plus constructor; no removed null behavior. Four grounded compiles. Original guarded image; recovered pages excluded.
