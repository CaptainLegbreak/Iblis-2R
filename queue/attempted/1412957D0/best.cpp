// Queues pValue for the context and, when it is the only queued value, passes it to every registered handler (each a
// 40-byte small-buffer object: bit 0 of the first word set means the object lives on the heap), then destroys and
// frees the handlers and empties the list.
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// volatile: the original loads the pointer into a register and tests it instead of comparing memory with 0.
extern void* volatile g_0000000141DCE268;   // 0x0000000141DCE268

struct Element_1407B06E0 { unsigned long long nValue; };
struct Deque_1407B06E0 { Element_1407B06E0** ppMap; unsigned long long nMapSize, nOffset, nSize; };
Element_1407B06E0* sub_00000001407B06E0(Deque_1407B06E0* pThis);   // 0x00000001407B06E0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Handler_1412957D0
{
    virtual void Destroy(int bFree);
    virtual void Handle(void* pValue);
};

union Slot_1412957D0
{
    unsigned long long nBits;
    unsigned char nTag;
    char aStorage[0x28];

    Handler_1412957D0* Get()
    {
        if (nTag & 1)
            return reinterpret_cast<Handler_1412957D0*>(nBits & ~1ull);
        return reinterpret_cast<Handler_1412957D0*>(this);
    }
};

struct Context_1412957D0
{
    Slot_1412957D0* pHandlers;          // 0x00
    unsigned long long nHandlers;       // 0x08
    char pad10[0x08];
    Deque_1407B06E0 queue;              // 0x18
};

// 0x00000001412957D0
void sub_00000001412957D0(Context_1412957D0* pThis, void* pValue)
{
    if (g_0000000141DCE268)
        GetCurrentThreadId();
    sub_00000001407B06E0(&pThis->queue)->nValue = (unsigned long long)pValue;
    if (pThis->queue.nSize != 1)
        return;
    for (Slot_1412957D0* pSlot = pThis->pHandlers; pSlot != pThis->pHandlers + pThis->nHandlers; ++pSlot)
        pSlot->Get()->Handle(pValue);
    for (Slot_1412957D0* pSlot = pThis->pHandlers; pSlot != pThis->pHandlers + pThis->nHandlers; ++pSlot)
    {
        Handler_1412957D0* pHandler = pSlot->Get();
        if (pHandler)
        {
            pHandler->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(pSlot));
        }
    }
    pThis->nHandlers = 0;
}
