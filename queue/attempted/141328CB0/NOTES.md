
## 2r-l4k9 (claude-cloud-l4), 2026-12-21 23:05:26Z

Reads a start time (double) from the source via 0x1413269B0 into state+0x180, refreshes the state's clock with
0x141320FD0(&state->dStart, state+0xB8, state->nRate at +0x120), sets +0xB0 to -1 and stamps +0xAC with the Unix
time in seconds (FILETIME from g_141D1CA40, x100 plus 0x5E6684F4B3960000, / 1e9), as in 0x14005C210.

best.cpp is 3 bytes off (one stack offset). Both reads sit in inline helpers so the double and the FILETIME share
[rsp+0x30], which the original does. The only difference left is where the FILETIME-to-ULARGE_INTEGER copy goes:
the original uses [rsp+0x38], ours [rsp+0x40]. Tried: declaration orders, scoping, unions (stamp becomes a register),
__forceinline helpers, the helper taking a FILETIME pointer as 0x140090F10 does.
