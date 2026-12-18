struct D2GameStrc;
struct D2AiMinionStrc { int nUnitId; D2AiMinionStrc* pNext; };
struct D2AllocatorStrc;
struct D2AllocatorVTable { void* pUnused[4]; void (*pfnFree)(D2AllocatorStrc*, void*); };
struct D2AllocatorStrc { const D2AllocatorVTable* pVTable; };
void sub_0000000140A20BB0(); // 0x0000000140A20BB0
D2AllocatorStrc* sub_0000000140A20C80(); // 0x0000000140A20C80
// 0x00000001404A5240
void AIGENERAL_FreeMinionList(D2GameStrc*, D2AiMinionStrc* pMinion)
{
    while (pMinion)
    {
        D2AiMinionStrc* pNext = pMinion->pNext;
        sub_0000000140A20BB0();
        auto pAlloc = sub_0000000140A20C80();
        pAlloc->pVTable->pfnFree(pAlloc, pMinion);
        pMinion = pNext;
    }
}
