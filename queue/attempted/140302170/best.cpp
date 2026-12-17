struct HeapAllocator { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
extern char g_0000000141D0B100[]; // 0x0000000141D0B100
void sub_00000001407D0100(); // 0x00000001407D0100
inline void FreeHeap(void* pMemory)
{
    sub_00000001407D0100();
    if (pMemory) reinterpret_cast<HeapAllocator*>(g_0000000141D0B100)->Free(pMemory);
}
struct D2ListNode { void* p0; void* p8; D2ListNode* pNext; };
// 0x0000000140302170
void sub_0000000140302170(D2ListNode** ppHead)
{
    if (*ppHead)
    {
        D2ListNode* pNext = (*ppHead)->pNext;
        while (pNext)
        {
            D2ListNode* pNode = pNext;
            pNext = pNode->pNext;
            FreeHeap(pNode);
            if (pNext == *ppHead) break;
        }
        FreeHeap(*ppHead);
        *ppHead = nullptr;
    }
}
