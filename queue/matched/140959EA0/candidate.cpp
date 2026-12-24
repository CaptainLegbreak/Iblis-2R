struct D2Interface14092C060Strc
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern D2Interface14092C060Strc* g_0000000141E36910;   // 0x0000000141E36910

struct Callback_140959EA0
{
    void (*pfnCall)(void* pContext);    // 0x00
    void* pContext;                     // 0x08
};

struct Callbacks_140959EA0
{
    Callback_140959EA0* pData;          // 0x00
    unsigned long long nCount;          // 0x08
    long long nCapacity;                // 0x10
};

// Runs every callback that has a context, then frees the array when it owns its memory.
// 0x0000000140959EA0
void sub_0000000140959EA0(Callbacks_140959EA0* pCallbacks)
{
    for (Callback_140959EA0* pIt = pCallbacks->pData, *pEnd = pCallbacks->pData + pCallbacks->nCount; pIt != pEnd; ++pIt)
    {
        if (pIt->pContext)
            pIt->pfnCall(pIt->pContext);
    }
    if (pCallbacks->nCapacity >= 0)
    {
        g_0000000141E36910->Free(pCallbacks->pData);
        pCallbacks->pData = 0;
    }
}
