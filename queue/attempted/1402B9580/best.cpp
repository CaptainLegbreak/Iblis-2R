struct HeapAllocator { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
extern char g_0000000141C1BEE0[]; // 0x0000000141C1BEE0
void sub_000000014075F1C0(); // 0x000000014075F1C0
inline void FreeHeap(void* pMemory)
{
    sub_000000014075F1C0();
    if (pMemory) reinterpret_cast<HeapAllocator*>(g_0000000141C1BEE0)->Free(pMemory);
}
struct D2ListNode { void* p0; void* p8; D2ListNode* pNext; };
// 0x00000001402B9580
void sub_00000001402B9580(D2ListNode** ppHead)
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
