struct HeapAllocator { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct D2UnitEvent { int nUnknown; int nType; int nId; char gap[0x20-0xC]; D2UnitEvent* pPrevious; D2UnitEvent* pNext; };
struct D2UnitStrc { char unknown[0xE0]; D2UnitEvent* pEvents; };
// 0x000000014011F860
void sub_000000014011F860(D2UnitStrc* pUnit, void* pUnused, int nId)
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
            sub_000000014075F1C0();
            reinterpret_cast<HeapAllocator*>((char*)&allocator)->Free(pEvent);
        }
        pEvent = pNext;
    }
}
