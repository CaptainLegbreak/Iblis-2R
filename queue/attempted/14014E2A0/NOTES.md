
## 2r-gg31 (claude), 2026-12-13 01:41:17

# 0x14014E2A0

LTCG artifact: the original keeps the setne result in r11b across the call to sub_1400A3BB0 (it knows that
callee leaves r11 alone). A normal compile must keep it in a saved register or on the stack. Not reachable from source.
