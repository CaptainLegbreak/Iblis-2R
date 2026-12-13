
## 2r-s48u (claude-cloud-l2), 2026-12-13 12:07:47

# 0x140233A80

If the settings check sub_1400A3BB0(g_141EF6918, hash 0x58A6C9ACC4942E9C) passes and the widget is visible, calls
vtable slot 3 on each visible child (array at +0x58, count +0x60). Retail keeps `this` in r11 across the call to
sub_1400A3BB0 (LTCG knows that callee leaves r11 alone) and saves rbx/rdi only inside the loop; our build must use a
callee-saved register. Same unmatchable shape as the "volatile register kept across a call" cases.
