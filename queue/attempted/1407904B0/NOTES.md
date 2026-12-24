
## 2r-cl07 (claude), 2026-12-21 04:00:20Z

0x1407904B0: clears a holder: calls vtable slot 0x118 with a nulled out-pointer, then while +0x20 is non-zero keeps the
last item of +0x18 alive with an intrusive reference (+8 count; release = destruct through slot 0 with 0, then the
g_141CF8068/0x140771F10 free), calls slot 0xD8 with it, and finally runs 0x1407909A0 on +8, +0x28 and +0x18 (tail).
Ours (raw or RAII reference) is 190 vs 183: the compiler splits the null and non-null paths around the Remove call, and
uses home slots 0x30/0x38 where the original uses 0x38/0x40.
