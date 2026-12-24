struct HeapAllocator { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
inline void FreeHeap(void* pMemory)
{
    sub_000000014075F1C0();
    if (pMemory) reinterpret_cast<HeapAllocator*>((char*)&allocator)->Free(pMemory);
}
struct D2GameNode { char unknown[0xBB88]; D2GameNode* pNext; };
struct D2GameControl { char unknown[0x1438]; D2GameNode* pHead; };
struct D2GameStrc { char unknown[0x188]; D2GameControl* pControl; };
// 0x00000001402EBF60
void sub_00000001402EBF60(D2GameStrc* pGame)
{
    D2GameControl* pControl = pGame->pControl;
    if (pControl)
    {
        D2GameNode* pNode = pControl->pHead;
        while (pNode)
        {
            D2GameNode* pNext = pNode->pNext;
            FreeHeap(pNode);
            pNode = pNext;
        }
        FreeHeap(pControl);
        pGame->pControl = nullptr;
    }
}
