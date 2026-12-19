
## 2r-uct3 (claude), 2026-12-19 20:43:06

# 0x1407EECD0

Copy-constructs Settings_1407EED70 (pairs zeroed then assigned p8 then p0, like sub_1407EED70) into pResult, merges pOverrides with sub_1407EED70, returns pResult.
Blocked by whole-program optimisation: the original keeps pResult in rcx across the call (mov rax, rcx after it), so it never saves a register. Also needs an explicit copy that skips the padding words at +4 and +0x54.
