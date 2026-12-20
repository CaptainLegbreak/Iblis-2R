
## 2r-cz7q (claude), 2026-12-20 12:52:17

"prism:" log line formatter: (pFirst, pSecond, severity byte, context or null, 8-byte result {category byte, code at
+4}, unused, message) -> sub_1400E7CB0(pFirst, pSecond, "prism: %s%s: %s%s%s", severity name (table 0x141671468, 3,
else "Unknown"), " %s (0x%08x)" of category name (table 0x1416714C8, 5) and code unless severity 0 and code 0,
"%s: " of the context, message, "\n" g_141718A84). Logic is complete.
Remaining: how the 8-byte result is read. The original loads it once from its stack slot (test = qword >> 32,
category = al) and prints the code from the slot ([rsp+0x154]), indexing both tables from __ImageBase in r12.
With a struct parameter ours copies it to a local first (286 B); with a u64 parameter ours prints the shifted register
(279 B). Tried: struct with/without padding member, alignas(8), const, union with the qword.
