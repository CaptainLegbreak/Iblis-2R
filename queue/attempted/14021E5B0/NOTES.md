
## 2r-38pl (claude-cloud), 2026-12-14 16:05:27

# 0x14021E5B0 offset a point (plus an extra offset when a flag hash is set)
- The original keeps the packed point in r11 across the call to 0x1400A3BB0 (a volatile register), so LTCG knew that callee leaves r11 alone (interprocedural register allocation). A normal compile spills or uses a callee-saved register, so the frame and body differ. Source shape in this candidate is right otherwise (flag hash 0xF2D7CF8E9CC08212 on g_141EF6918).
