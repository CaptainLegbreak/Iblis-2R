
## 2r-l35k (claude), 2026-12-24 04:00:01Z

ACT2Q2_Callback11_ScrollMessage (Codex a2q2.cpp). Everything equal but for one assert block: the image puts the assert of case 335 (the flags test after
DeleteItem) first after the return, ours puts the five in the order 339..335; the four bytes are the longer jump to it.
`if (pQuestFlags) { set; call; break; } D2_ASSERT(false);` in case 335 gives the image's order of the asserts, but then the cases 336 to 338 share their last
two instructions (589 bytes). Tried with it: break or return, every order of the cases, an early return on the NPC, three forms of the setter.
The empty flag's home slot needs `D2QuestDataStrc* pQuestData = pData;`.
