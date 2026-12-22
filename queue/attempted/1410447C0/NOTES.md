
## 2r-cl07 (claude), 2026-12-22 07:54:05Z

# 0x1410447C0 notes (2r-cl07, Dec 22)

Constructor: it checks under the g_141E2A238 lock whether g_141DEA108 is set, and if so registers the object (sub_141043AB0 when g_141E0F1E0 is empty, then sub_1407EEF60). It zero-initialises the base (vtable g_1417560E8), constructs the member at +0x50 (sub_1410449D0) and sets the final vtables (g_1417BC010, member g_1417BBF80), then +0xD0 = 0.

The zero in r9 and the member pointer in rcx are both kept across the call to sub_1410449D0 and reused after it (`mov [rcx], rax`, `mov [rdi+0xd0], r9`). That is link-time register knowledge: LTCG knows that callee leaves r9 and rcx alone. Our compiler must reload them, so this cannot match.
