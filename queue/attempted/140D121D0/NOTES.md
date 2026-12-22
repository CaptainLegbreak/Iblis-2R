
## 2r-8hy5 (claude), 2026-12-22 03:39:39Z

# 0x140D121D0 notes (2r-8hy5)

Settings panel command handler (null command returns). "Close": for each of 0x140D12120() and 0x1406790C0(), when it
returns a panel, posts PanelManager/ClosePanel with the panel's name (+8) using the 0x140690FC0 event-post template;
any other non-empty command posts SettingsPanelMessage/ToggleChildPanel with the command text. Hash the two names
into locals in order (target first, then action): passing them as call arguments evaluates them right to left.
candidate.cpp is 665 bytes vs 664. Left: the inlined compare with "Close" (first char folded to 0x43, the literal
pointer starts at "lose"). The original keeps the literal pointer in rcx (loaded right after the first command byte,
loads *p then increments) and the command byte in r8d; ours swaps those registers. Tried pointer, index, mixed and
int-returning compare loops and the strcmp intrinsic.
