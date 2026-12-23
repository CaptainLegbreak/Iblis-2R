
## 2r-8osc (claude), 2026-12-23 23:27:54Z

Logic complete. The attack-skill search is entered by a jump to its test (see the question on 0x14028FAC0 in docs/handoff/verifier-requests.md); same helper in 0x1401BB1C0 and 0x1401BB3F0. Left besides that: -1 is not shared with the exits (mov ecx,0FFFFFFFFh there), nY read before the skill id, rsi saved late (frame 0x50), direction done in al (sub al,8; and al,3Fh).
