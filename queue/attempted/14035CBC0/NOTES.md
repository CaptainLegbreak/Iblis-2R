
## 2r-l40k (claude), 2026-12-23 22:48:38Z

# 0x14035CBC0 SCMD_SendUnitLifeAndPositionUpdate (lane 2r-l40k)
best.cpp has the whole D2R body (client player getter, minion owner, life sync at monster data +0x50, packets 0x7F
and 0x90 sent through g_0000000141A04A30). Registers and almost all blocks match; three things are left:
1. The first packet's {begin, end} range sits at [rsp+0x40] in ours (sharing the 0x90 packet's slot); the original
   keeps both ranges at [rsp+0x20]. Reference or temporary forms of the range made no difference.
2. In the minion life check the original has its own "return 0" block right after `cmp [lifesync+4], life`; ours
   shares one block with the zero-difference test. Early-return and nested forms of SCMD_ShouldSendLifeUpdate move it around.
3. In the X getter the original writes `mov rdx, rdi` (path = 0) on the no-path branch before reusing rdx for Y.
asmclimb (8 min) found nothing better.
