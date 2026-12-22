struct Delegate_140618A80
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

// The component: a float that starts at 10 and a flag that starts clear.
struct Component_140618A80
{
    float fValue;                           // 0x00
    bool bFlag;                             // 0x04
};

struct Payload_140618A80
{
    Component_140618A80* pBegin;            // 0x00
    Component_140618A80* pEnd;              // 0x08
    Component_140618A80* pCapacity;         // 0x10
};

// Paged sparse set of the component, with its packed values and the construct and update delegates.
struct Pool_140618A80
{
    char _unk0x00[0x8];
    unsigned int** ppPages;                 // 0x08
    unsigned int** ppPagesEnd;              // 0x10
    char _unk0x18[0x38 - 0x18];
    Payload_140618A80 tPayload;             // 0x38
    Delegate_140618A80* pConstructBegin;    // 0x50
    Delegate_140618A80* pConstructEnd;      // 0x58
    char _unk0x60[0x80 - 0x60];
    Delegate_140618A80* pUpdateBegin;       // 0x80
    Delegate_140618A80* pUpdateEnd;         // 0x88
};

struct Pool_14053C510;
struct Registry_14053C510
{
    Pool_14053C510& Assure();   // 0x000000014053C510
};
// iblis: differs the sparse-set insert the other unit declared on its notifier view; this unit sees the whole pool
void sub_00000001405394F0(Pool_140618A80* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the vector's push_back, declared here on the component's payload
void sub_000000014061D980(Payload_140618A80* pPayload, Component_140618A80* pValue);   // 0x000000014061D980

static __forceinline bool Contains_140618A80(Pool_140618A80* pPool, unsigned int nEntity)
{
    unsigned long long nPage = (nEntity >> 8) & 0xFFF;
    unsigned int** ppPages = pPool->ppPages;
    return nPage < (unsigned long long)(pPool->ppPagesEnd - ppPages) && ppPages[nPage]
        && (ppPages[nPage][nEntity & 0xFF] & 0xFFFFF) != 0xFFFFF;
}

// emplace_or_replace for the component with its default value: replaces it and tells the update delegates when the
// entity has it already, otherwise adds it and tells the construct delegates; returns the entity's component.
// 0x0000000140618A80
Component_140618A80* sub_0000000140618A80(Registry_14053C510* pRegistry, unsigned int nEntity)
{
    Pool_140618A80* pPool = (Pool_140618A80*)&pRegistry->Assure();
    if (Contains_140618A80(pPool, nEntity))
    {
        Component_140618A80 tValue = { 10.0f, false };
        pPool->tPayload.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]] = tValue;
        Delegate_140618A80* pEnd = pPool->pUpdateEnd;
        for (Delegate_140618A80* pDelegate = pPool->pUpdateBegin; pDelegate != pEnd; ++pDelegate)
            pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
        return &pPool->tPayload.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
    }
    else
    {
        Component_140618A80 tValue = { 10.0f, false };
        sub_000000014061D980(&pPool->tPayload, &tValue);
        sub_00000001405394F0(pPool, nEntity);
        Delegate_140618A80* pEnd = pPool->pConstructEnd;
        for (Delegate_140618A80* pDelegate = pPool->pConstructBegin; pDelegate != pEnd; ++pDelegate)
            pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
        return &pPool->tPayload.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
    }
}
