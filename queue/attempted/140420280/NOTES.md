
## 2r-l7c7 (claude-cloud7), 2026-12-13 10:07:10

# 0x140420280 (2r-l7c7)
candidate.cpp is identical to retail except the NPC constant: retail does `mov r8d, 0x94; cmp si, r8w`, ours
`mov eax, 0x94; cmp si, ax` (2 bytes shorter). Tried early-return form, single return expression, switch,
unsigned short and int parameter. Prototype of 0x140386030 taken from the tree: int(void* pFirst, void* pSecond),
called here as (pPlayer, pQuestData->pGame).
