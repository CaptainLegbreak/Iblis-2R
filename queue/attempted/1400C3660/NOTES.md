
## 2r-cx7a (claude), 2026-12-23 02:33:12Z

Sets a skill's charges (stat 204) on the unit or on its first item that has the skill; logic complete, all calls named. One place left: before the call to 0x140254320, whose third argument LTCG dropped. With the clamped count passed there (y3) nMaximum gets r9d as in the original, but the count then lives in r8d instead of eax and a move is added; with any other value nMaximum goes to ecx. What the original passed there is the open question. The loop's double null test comes from holding the first list in a one-member struct.
