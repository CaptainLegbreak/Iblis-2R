
## 2r-s48u (claude-cloud-l2), 2026-12-22 05:39:24Z

# 0x140CA5BF0 (scalar deleting destructor of a 0x6D00-byte screen object)

candidate.cpp is right in structure (sibling of verified 0x140D2CE00 and 0x140CA7850) but 3 bytes short: our
compile keeps 0 in rsi (`xor esi,esi`) for the two global clears (g_141CFB8C8, g_141CFB8D0), the capacity compares
and the string's null store; the image writes every zero as an immediate and uses rsi only for the item loop.
No source change tried yet beyond the obvious; likely a PGO/codegen choice.
