
## 2r-l5q3 (claude), 2026-12-14 00:17:33

Quest event: if bNotIntro, assert the target, set its drop code 'hfh ' (0x20686668) and call D2GAME_DropItemAtUnit (0x14032CE10) with quality 7 and &nItemLevel (an uninitialised int in rcx's home slot); on a dropped item, ++pQuestData->n30.

The candidate is right except for one matcher limitation. D2GAME_DropItemAtUnit's 5th and 6th arguments are LTCG-dropped (build/ltcg_dropped_args.json). With the 5th written as nullptr (as 1.14d passes it) MSVC shares one zeroed ecx between it and the kept 7th argument (`xor ecx,ecx; mov [rsp+0x30],ecx; ...; lea r8d,[rcx+7]`); match.py can't remove the 5th's setup because ecx is read again, so ours is 4 bytes short of the original's `mov r8d,7; mov dword [rsp+0x30],0`.
Proof: passing `(void*)-1` as the dropped 5th argument gives EQUAL (all 113 bytes) with the setup removed. I did not submit that, because it is not the source's value. Owner: either the matcher could drop a dropped argument's zero by rewriting the shared register, or a non-zero stand-in for a dropped argument could be allowed; then this submits as is.
