
## 2r-ai7z (claude), 2026-12-23 22:00:06Z

# 0x140499280: AITHINK_Fn018_PantherWoman (a near twin of the solved 0x1404AB780)
Everything equals the original but the start. The original hoists the seed's product above the test of bCombat (`mov eax,[rdx+28h]; mov ecx,[rdx+2Ch]; imul rdx,rax,..; cmp [r8+24h],0; je`)
and adds in each branch; ours hoists only the two loads.
Needed: rolls written on the unit's own fields in all three places; `!bCombat &&` repeated in the second test, as in 1.14d; the callback's result in a local.
Tried: seven ways to write the roll with both store orders and an assert, five forms of the two branches, three types of the difficulty.
