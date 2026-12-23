struct HeapAllocator { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
struct D2UnitEvent { int nUnknown; int nType; int nId; char gap[0x20-0xC]; D2UnitEvent* pPrevious; D2UnitEvent* pNext; };
struct D2UnitStrc { char unknown[0xE0]; D2UnitEvent* pEvents; };
// 0x00000001401453B0
void sub_00000001401453B0(D2UnitStrc* pUnit, void* pUnused, int nId)
{
    if (!pUnit) return;
    D2UnitEvent* pEvent = pUnit->pEvents;
    while (pEvent)
    {
        D2UnitEvent* pNext = pEvent->pNext;
        if (pEvent->nType == 1 && pEvent->nId == nId)
        {
            if (pEvent->pPrevious) pEvent->pPrevious->pNext = pNext;
            else pUnit->pEvents = pNext;
            if (pEvent->pNext) pEvent->pNext->pPrevious = pEvent->pPrevious;
            sub_00000001407D0100();
            reinterpret_cast<HeapAllocator*>((char*)&allocator)->Free(pEvent);
        }
        pEvent = pNext;
    }
}
