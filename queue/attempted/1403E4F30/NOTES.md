
## 2r-l37k (claude), 2026-12-24 03:05:51Z

# 0x1403E4F30 (2r-l37k) — minion formation spawn: logic done, spills left

Spawns nCount monsters (arg 5) around a unit in one of three six-spot formations (arg 6, unsigned, >2 -> 0; offsets
{dx,dy} at 0x1416472C0[shape][spot]), starting at seed % 6 and stepping (spot + 5) % 6, through 0x1403E3D80 with the
same parameter block as 0x1403E5390; each spawn gets AIGENERAL_SetOwnerData and AllocMinionList (same inlines as
0x1403D81F0's best.cpp). Returns whether any spawned. The 4th parameter (r9) is the x coordinate's variable: the
original stores r9d to its home at entry and keeps x there; callers never set r9 (the "argument 3 dropped" of
0x1403E2AB0's notes is this).

best.cpp has every operation; the rest is register and spill-slot choice: the original keeps x in r9's home (0xC8), the
owner id in rdx's home (0xB8), shape*6 as a qword at [rsp+20h] and the room at [rsp+28h], with the table index built in
64 bits (`lea rcx,[rdi+rdi*2]; lea r8,[rcx+rcx]`) and the spot update scheduled before the table read. Ours spills x to
rdx's home and the owner id to [rsp+20h], and has no entry store of r9d.
