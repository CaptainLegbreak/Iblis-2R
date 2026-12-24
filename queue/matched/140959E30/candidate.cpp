// Runs a list of callbacks (each called with its own argument, skipping those with none), then frees the list's
// storage when the list owns it.
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Callback_140959E30
{
    void (*pfnCallback)(void* pArgument);   // 0x00
    void* pArgument;                        // 0x08
};

struct CallbackList_140959E30
{
    Callback_140959E30* pData;              // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bInline : 1;
};

// 0x0000000140959E30
void sub_0000000140959E30(CallbackList_140959E30* pList)
{
    Callback_140959E30* pEnd = pList->pData + pList->nSize;
    for (Callback_140959E30* pCallback = pList->pData; pCallback != pEnd; ++pCallback)
    {
        if (pCallback->pArgument)
            pCallback->pfnCallback(pCallback->pArgument);
    }

    if (!pList->bInline)
    {
        void* pMemory = pList->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pList->pData = nullptr;
    }
}
