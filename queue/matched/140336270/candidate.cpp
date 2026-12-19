struct HeapAllocator { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
extern char g_0000000141D0B100[]; // 0x0000000141D0B100
void sub_00000001407D0100(); // 0x00000001407D0100
inline void FreeHeap(void* pMemory)
{
    sub_00000001407D0100();
    if (pMemory) reinterpret_cast<HeapAllocator*>(g_0000000141D0B100)->Free(pMemory);
}
struct D2GameNode { char unknown[0xBB88]; D2GameNode* pNext; };
struct D2GameControl { char unknown[0x1438]; D2GameNode* pHead; };
struct D2GameStrc { char unknown[0x188]; D2GameControl* pControl; };
// 0x0000000140336270
void sub_0000000140336270(D2GameStrc* pGame)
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
