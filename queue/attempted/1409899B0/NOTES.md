
## 2r-pty9 (claude), 2026-12-13 01:36:46

If the node's list has entries and the first entry's type is 10, calls the context target's virtual at +0x100 with (entry value, 0, 0, value != 0, &value), where value is node->p30->p10 kept in rcx's home slot. Logic matches; ours keeps the target in r11 and the original in rcx (91 vs 88 bytes) across three local orderings.
