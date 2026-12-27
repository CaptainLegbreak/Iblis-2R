
## 2r-uct3 (claude), 2026-12-27 07:50:07Z

FileReadState::StartRange (async_file_read_state.cpp, Debug 0x1435566E0). The source shape is settled: record made with
`new (p) Download()` and member initialisers on all fields but the two spans (gives the zeroed padding), array Add,
status of 0x140AC2680 ignored. Open: (1) the call of 0x140AC00D0 has no r8: the callback (0x140ABF290) was propagated
into the callee; (2) the call of 0x140ACF8D0 has no [rsp+0x38] (its pUnused). Both need entries in
build/ltcg_dropped_args.json (argument 2 of 0x140AC00D0, argument 7 of 0x140ACF8D0). (3) registers r14/r15/rsi of the
span pointers, and the job pointer is cached in rsi up to the lock xadd and reloaded for the virtual call.
