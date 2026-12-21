// Queues pValue for the context and, when it is the only queued value, passes it to every registered handler (each a
// 40-byte small-buffer object: bit 0 of the first word set means the object lives on the heap), then destroys and
// frees the handlers and empties the list.
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// volatile: the original loads the pointer into a register and tests it instead of comparing memory with 0.
extern void* volatile g_0000000141EBD620;   // 0x0000000141EBD620

struct Element_140821800 { unsigned long long nValue; };
struct Deque_140821800 { Element_140821800** ppMap; unsigned long long nMapSize, nOffset, nSize; };
Element_140821800* sub_0000000140821800(Deque_140821800* pThis);   // 0x0000000140821800

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Handler_14131BD80
{
    virtual void Destroy(int bFree);
    virtual void Handle(void* pValue);
};

union Slot_14131BD80
{
    unsigned long long nBits;
    unsigned char nTag;
    char aStorage[0x28];

    Handler_14131BD80* Get()
    {
        if (nTag & 1)
            return reinterpret_cast<Handler_14131BD80*>(nBits & ~1ull);
        return reinterpret_cast<Handler_14131BD80*>(this);
    }
};

struct Context_14131BD80
{
    Slot_14131BD80* pHandlers;          // 0x00
    unsigned long long nHandlers;       // 0x08
    char pad10[0x08];
    Deque_140821800 queue;              // 0x18
};

// 0x000000014131BD80
void sub_000000014131BD80(Context_14131BD80* pThis, void* pValue)
{
    if (g_0000000141EBD620)
        GetCurrentThreadId();
    sub_0000000140821800(&pThis->queue)->nValue = (unsigned long long)pValue;
    if (pThis->queue.nSize != 1)
        return;
    for (Slot_14131BD80* pSlot = pThis->pHandlers; pSlot != pThis->pHandlers + pThis->nHandlers; ++pSlot)
        pSlot->Get()->Handle(pValue);
    for (Slot_14131BD80* pSlot = pThis->pHandlers; pSlot != pThis->pHandlers + pThis->nHandlers; ++pSlot)
    {
        Handler_14131BD80* pHandler = pSlot->Get();
        if (pHandler)
        {
            pHandler->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(pSlot));
        }
    }
    pThis->nHandlers = 0;
}
