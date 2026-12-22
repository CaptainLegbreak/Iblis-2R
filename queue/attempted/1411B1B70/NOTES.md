
## 2r-mkh0 (esk), 2026-12-16 23:22:29

158B, relocation/scheduling mismatch; 7 recorded compiles. Generated message string destructor: native thisRSI/stringRDI vs ours thisRDI/stringRSI, same calls/conditions/layout; ours restoresRSI before final base-vtable write, shifting relocation. Natural string-member reread162B; cached pointer before vtable store restores158B. Volatile/plain vptr, destructor wrapper/direct lifecycle body, inline delete helper/manual string destructor are body-flat. Genuine global operator delete remains out-of-line122B even forceinline; class-specific inline deallocation view158B models actual engine delete and is explicitly labelled. Fresh global-deletion boundary/register-allocation mechanism needed; no wider repeat of same grammar. Strongest natural hierarchy+cached pointer source retained. Guarded documented original image; recovered pages excluded.

## 2r-9zy1 (claude), 2026-12-22 04:47:11Z

# 0x1411B1B70

Draft from tools/family.py; what each gave:
- family of 1411CF260: INCONSISTENT the bytes are equal, but the source disagrees with the verified tree (docs/CONSISTENCY.md): candidate.cpp:62: global g_00000001417CFC88 is declared char[] here but void*[] by its declarations in 1 unit(s); use that prototype, or say why it must differ with `// iblis: differs <reason>` on the next li
