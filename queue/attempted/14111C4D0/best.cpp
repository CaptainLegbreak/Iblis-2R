struct sub_000000014111C4D0_Config
{
    char pad0x000[0x2C0];
    int nId;                                // 0x2C0
};

struct sub_000000014111C4D0_Context
{
    void* pUnk00;
    sub_000000014111C4D0_Config* pConfig;   // 0x08
    void** ppKey;                           // 0x10
    bool* pFound;                           // 0x18
};

// 0x00000001411459C0
void* sub_00000001411459C0(void* pSource, int nId);

// 0x0000000141119120
void* sub_0000000141119120(void* pEntry, void* pKey);

// 0x000000014111C4D0
void sub_000000014111C4D0(sub_000000014111C4D0_Context* pThis, void* pSource)
{
    void* pEntry = sub_00000001411459C0(pSource, pThis->pConfig->nId);
    if (pEntry == nullptr || sub_0000000141119120(pEntry, *pThis->ppKey) == nullptr)
    {
        *pThis->pFound = false;
    }
}
