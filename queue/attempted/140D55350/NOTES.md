
## 2r-c1a7 (claude-cloud-c1), 2026-12-14 22:28:09

# 0x140D55350

Best source matches every byte except one instruction: our `mov rcx, rdi` before `call 0x140BBA110`.
0x140BBA110 never reads rcx (it starts with `mov rbx, rdx; test rdx, rdx`), so LTCG dropped the first-argument setup at this call site. The matcher removes dropped arguments only for listed callees and never rcx (docs/MATCHING_LESSONS.md, "LTCG drops unused arguments"). An uninitialized first argument made it worse (148 bytes).
The import slot 0x1415DCDE8 is ShowWindow(hWnd, SW_MINIMIZE): it gets the game window g_141F26598 and 6.
