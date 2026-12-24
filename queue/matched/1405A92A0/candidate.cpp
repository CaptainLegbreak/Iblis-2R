struct Delegate_1405A92A0
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

// The component: a float that starts at 10 and a flag that starts clear.
struct Component_1405A92A0
{
    float fValue;                           // 0x00
    bool bFlag;                             // 0x04
};

struct Payload_1405A92A0
{
    Component_1405A92A0* pBegin;            // 0x00
    Component_1405A92A0* pEnd;              // 0x08
    Component_1405A92A0* pCapacity;         // 0x10
};

// Paged sparse set of the component, with its packed values and the construct and update delegates.
struct Pool_1405A92A0
{
    char _unk0x00[0x8];
    unsigned int** ppPages;                 // 0x08
    unsigned int** ppPagesEnd;              // 0x10
    char _unk0x18[0x38 - 0x18];
    Payload_1405A92A0 tPayload;             // 0x38
    Delegate_1405A92A0* pConstructBegin;    // 0x50
    Delegate_1405A92A0* pConstructEnd;      // 0x58
    char _unk0x60[0x80 - 0x60];
    Delegate_1405A92A0* pUpdateBegin;       // 0x80
    Delegate_1405A92A0* pUpdateEnd;         // 0x88
};

struct Pool_1404CDC70;
struct Registry_1404CDC70
{
    Pool_1404CDC70& Assure();   // 0x00000001404CDC70
};
// iblis: differs the sparse-set insert the other unit declared on its notifier view; this unit sees the whole pool
void sub_00000001404CAC50(Pool_1405A92A0* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the vector's push_back, declared here on the component's payload
void sub_00000001405AE020(Payload_1405A92A0* pPayload, Component_1405A92A0* pValue);   // 0x00000001405AE020

static __forceinline bool Contains_1405A92A0(Pool_1405A92A0* pPool, unsigned int nEntity)
{
    unsigned long long nPage = (nEntity >> 8) & 0xFFF;
    unsigned int** ppPages = pPool->ppPages;
    return nPage < (unsigned long long)(pPool->ppPagesEnd - ppPages) && ppPages[nPage]
        && (ppPages[nPage][nEntity & 0xFF] & 0xFFFFF) != 0xFFFFF;
}

// emplace_or_replace for the component with its default value: replaces it and tells the update delegates when the
// entity has it already, otherwise adds it and tells the construct delegates; returns the entity's component.
// 0x00000001405A92A0
Component_1405A92A0* sub_00000001405A92A0(Registry_1404CDC70* pRegistry, unsigned int nEntity)
{
    Pool_1405A92A0* pPool = (Pool_1405A92A0*)&pRegistry->Assure();
    if (Contains_1405A92A0(pPool, nEntity))
    {
        Component_1405A92A0 tValue = { 10.0f, false };
        pPool->tPayload.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]] = tValue;
        Delegate_1405A92A0* pEnd = pPool->pUpdateEnd;
        for (Delegate_1405A92A0* pDelegate = pPool->pUpdateBegin; pDelegate != pEnd; ++pDelegate)
            pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
        return &pPool->tPayload.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
    }
    else
    {
        Component_1405A92A0 tValue = { 10.0f, false };
        sub_00000001405AE020(&pPool->tPayload, &tValue);
        sub_00000001404CAC50(pPool, nEntity);
        Delegate_1405A92A0* pEnd = pPool->pConstructEnd;
        for (Delegate_1405A92A0* pDelegate = pPool->pConstructBegin; pDelegate != pEnd; ++pDelegate)
            pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
        return &pPool->tPayload.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
    }
}
