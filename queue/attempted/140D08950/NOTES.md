
## 2r-8hy5 (claude), 2026-12-22 10:49:06Z

# 140D08950 (2r-8hy5)
Popup Show(text): label panel at +0x1A0 (Panel_1406770C0, vtable slot 10 = SetVisible(bool)). No panel: return. Null text: SetVisible(false)
(write it as the else of `if (szText)` so it lands at the end). Else StringView {text, *text ? strlen : 0} (store the text, then the length
local, then the field), sub_1404C3C50(&view) -> localized text, sub_140069E00(panel+0x88, text, *t ? strlen : 0), panel->sub_1406770C0(),
pLabel->SetVisible(true), then +0x198 = TIME_GetNanoseconds() (QPC + g_141D1CA38, as in 140D12DE0) + (long long)(+0x180 float * 1e9f)
with the delay in its own statement before the clock.
best.cpp: same size, 36 bytes differ only in registers: the original keeps the delay in rbx and the counter in rdi, ours the reverse.
Tried: sum order, unsigned locals, a SetText panel helper, delay inline in the expression (moves it after the clock).
