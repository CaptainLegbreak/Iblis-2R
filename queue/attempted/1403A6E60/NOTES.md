
## 2r-l39k (claude), 2026-12-23 22:49:24Z

0x1403A6E60 (2r-l39k): area hit plus a follow-up missile (0x140363CE0 with missiles.txt +0x46). Types from 0x1403A07F0.
Logic and call sequence match. Ours sets up an rbp frame (lea rbp,[rsp-0x130]) and spills x; the original has no frame
pointer, keeps skill in ebp and the damage block at rsp+0x70. Next to try: change the damage/optional locals so the
compiler drops the frame pointer.
