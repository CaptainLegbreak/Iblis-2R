
## 2r-c104 (claude), 2026-12-20 01:34:12

# 0x14118F360 (protobuf ByteSize + varint length prefix)

Source is right in shape (eight one-byte optional fields, `if (pUnknown && pUnknown->p8) n += Size(&pUnknown)`,
cache, `return VarintSize32(n) + n`): ours is instruction for instruction the same except register allocation.
The original keeps the running size in r8 across the call to 0x140A6CFB0 (LTCG inter-procedural register
allocation: it knows Size() leaves r8-r11 alone), so it needs no callee-saved register (`sub rsp,0x28`, no
push). Our compile must save rbx/rdi. Same blocker as 0x1407408A0 (docs/notes/claude.md, 2026-12-16): needs the
"register-allocation stub, not compared" support in match.py, which is the owner's call.
