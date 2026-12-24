
## 2r-cl07 (claude), 2026-12-22 07:54:05Z

# 0x140FC04F0 notes (2r-cl07, Dec 22)

Constructor: it checks under the g_141D3AF88 lock whether g_141CFAEF8 is set, and if so registers the object (sub_140FBF7E0 when g_141D1FFA8 is empty, then sub_14077DE40). It zero-initialises the base (vtable g_141668FC0), constructs the member at +0x50 (sub_140FC0700) and sets the final vtables (g_1416CE9A0, member g_1416CEA00), then +0xD0 = 0.

The zero in r9 and the member pointer in rcx are both kept across the call to sub_140FC0700 and reused after it (`mov [rcx], rax`, `mov [rdi+0xd0], r9`). That is link-time register knowledge: LTCG knows that callee leaves r9 and rcx alone. Our compiler must reload them, so this cannot match.
