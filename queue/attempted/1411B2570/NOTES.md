
## 2r-7a4c (claude), 2026-12-13 23:17:25

# Notes

Protobuf 2.6 generated Clear() with UnknownFieldSet::Clear()/ClearFallback() inlined across units (LTCG). The source
gives the same length and instructions; only the shrink-wrapped save of the loop counter's register differs: the
original puts it in rdx's home slot ([rsp+0x38]), ours in rcx's ([rsp+0x30]). The same 2-byte difference shows in the
whole family (0x14117AAC0 too). Tried: the has-bits and ZR_ memsets, an unused second parameter, the loop as an
inline helper taking the message, an embedded UnknownFieldSet with inline Clear/ClearFallback members (also
__forceinline). None moved the slot.
