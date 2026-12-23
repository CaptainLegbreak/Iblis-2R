struct D2Interface14092C060Strc
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern D2Interface14092C060Strc* g_0000000141F25B80;   // 0x0000000141F25B80
// iblis: differs called here through its Free slot; the other units name it by the slot they call

struct Callback_1409CCAB0
{
    void (*pfnCall)(void* pContext);    // 0x00
    void* pContext;                     // 0x08
};

struct Callbacks_1409CCAB0
{
    Callback_1409CCAB0* pData;          // 0x00
    unsigned long long nCount;          // 0x08
    long long nCapacity;                // 0x10
};

// Runs every callback that has a context, then frees the array when it owns its memory.
// 0x00000001409CCAB0
void sub_00000001409CCAB0(Callbacks_1409CCAB0* pCallbacks)
{
    for (Callback_1409CCAB0* pIt = pCallbacks->pData, *pEnd = pCallbacks->pData + pCallbacks->nCount; pIt != pEnd; ++pIt)
    {
        if (pIt->pContext)
            pIt->pfnCall(pIt->pContext);
    }
    if (pCallbacks->nCapacity >= 0)
    {
        g_0000000141F25B80->Free(pCallbacks->pData);
        pCallbacks->pData = 0;
    }
}
