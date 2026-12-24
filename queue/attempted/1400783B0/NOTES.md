
## 2r-8hy5 (claude), 2026-12-22 08:25:17Z

# 1400783B0 — register a callback in a free slot of the global table; point the handle at it

Best: 216 vs 222 (scripts: 087170.py). Logic matches: inline callable {vtable g_14162C000, capture} on the stack
(no arrays in it, or /GS appears); head = sub_14007A390(); slot = bsf(head->free), clear it, id = slot + 1;
sub_14007BD30(head, &result, slot, &id); sub_14007BF60(&result.node->callback, &callable); key = node->+8;
destroy the callable (scope it so its destructor runs there); then the handle move-assign with forwarding chain
(as in matched 140078AF0) and the moved-from temp's sub_14007A460(0).
Remaining: frame is 0x80 in the image (result at rsp+0x30, callable at +0x50), ours 0x70; bsf/btr use r9/r8/rdx in
the image vs rdx/r9/r8 ours.
