
## 2r-cl07 (claude), 2026-12-22 05:31:10Z

# 0x1414B67F0 notes (2r-cl07, Dec 22)

Botan EMSA1::name(): `return "EMSA1(" + m_hash->name() + ")";`. The hash's virtual +0x38 returns the name by value, then the library insert at 0x141442930 (marked middleware) puts "EMSA1(" in front, the string is moved into a temporary, 0x140BC1380 appends ")" (g_14171E338, length 1), the result is moved into the return slot, and both temporaries are destroyed (free through 0x1407C3A90 when the capacity is 16 or more).

Blocker: the original calls the insert with the string in rcx, the text in r8 and 6 in r9, and never sets rdx. Link-time code generation dropped the constant 0 offset from the callee. A normal declaration has to pass something in rdx. A float stand-in is read from the stack (movss xmm1), so it doesn't help.

The two string moves should be plain 32-byte copies followed by a reset of the source (size 0, capacity 15, first char 0). The byte loop in candidate.cpp needs replacing with a struct copy.
