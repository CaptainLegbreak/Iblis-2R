
## 2r-6yyw (claude), 2026-12-12 05:08:17

`mov rax,[rcx]; jmp [rax+0xA0]` with no REX on the jump (ff a0): the compiler's vcall thunk (`??_9`, slot 20) as in MATCHING_LESSONS ("Vtable-slot forwarders without a REX prefix"). An ordinary virtual call through a 21-slot interface gives `48 ff a0`. Left open: needs matcher support for vcall thunks as targets.
