
## 2r-cz7q (claude), 2026-12-20 01:48:33

# 0x14098A280 (three slot-31 binds through the game singleton) — chat 2r-cz7q

Closest source (best.cpp, C++17): same size and frame as the original (push rbp/rsi, rbx in rcx's home, rdi at
[rsp+0x40], the single handles in r8's and r9's home slots). It needed `pTarget28 = pPass->pTarget28` read into a
local and `pHandle = pGame->pHandle15E60` declared before the first Bind.

Only difference left (+0x3F): the original loads `pGame->pLink` (`mov rcx,[rax+0x2db8]`) between loading and storing
aHandles[0]; ours loads it after all three handle stores. Everything after is the same code shifted.
Tried without change: aHandles declared before/after pTarget28 and pHandle, element-by-element array stores, the
link or the commands pointer read into a local before the call. Worse: an initializer_list or const& wrapper for the
handles (loses the home-slot locals and the rbp/rsi frame), a pTarget20 local.
