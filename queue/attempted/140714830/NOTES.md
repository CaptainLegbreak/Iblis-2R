
## 2r-c9q7 (claude-cloud-c9), 2026-12-15 03:26:11

Protobuf Clear family (cf. 0x14081A8D0, 2r-38pl): has-bits test, field clears, name cleared unless it is g_0000000141DEAF58 (shift-form HasBit gives the shr/test al,1), has-bits zeroed, then the unknown-field set cleared through an inline helper taking UnknownSet*& (gives the reload of pUnknown after each 0x140A7D770 call). Only residue: the shrink-wrapped rdi save goes to [rsp+0x38] (rdx home) in the original, [rsp+0x30] (rcx home) ours. Tried: flat loop, helper by reference, __forceinline, a [&] lambda around the metadata clear, a const& alias of this. Possibly an LTCG/PGO frame-layout effect (MATCHING_LESSONS "Open family, home-slot order").
