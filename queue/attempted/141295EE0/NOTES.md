
## 2r-38pl (claude-cloud), 2026-12-14 15:54:45

# 0x141295EE0 nested-message writer (tag, cached size, two fields, unknown fields)
- The original keeps the message pointer in r11 across the calls to 0x140A6B9B0, 0x140711FE0 and the field-2 writer, and saves no rbx. That relies on LTCG knowing those callees leave r11 alone (interprocedural register allocation); a normal compile must use a callee-saved register, so the prologue and every access differ.
- Source in the shape of the tree's 0x1407182D0 otherwise lines up.
