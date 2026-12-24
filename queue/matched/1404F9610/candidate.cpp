struct Delegate_1404F9610
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

// Paged sparse set of an empty component: no values, only the entities and the construct and update delegates.
struct Pool_140525B20
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    unsigned int** ppPagesEnd;          // 0x10
    char _unk0x18[0x38 - 0x18];
    Delegate_1404F9610* pConstructBegin;    // 0x38
    Delegate_1404F9610* pConstructEnd;      // 0x40
    char _unk0x48[0x68 - 0x48];
    Delegate_1404F9610* pUpdateBegin;       // 0x68
    Delegate_1404F9610* pUpdateEnd;         // 0x70
};

struct Registry_140525B20
{
    Pool_140525B20& Assure();   // 0x0000000140525B20
};
void sub_00000001404CAC50(Pool_140525B20* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert the other unit declared on its notifier view; this unit sees the whole pool

static __forceinline bool Contains_1404F9610(Pool_140525B20* pPool, unsigned int nEntity)
{
    unsigned long long nPage = (nEntity >> 8) & 0xFFF;
    unsigned int** ppPages = pPool->ppPages;
    return nPage < (unsigned long long)(pPool->ppPagesEnd - ppPages) && ppPages[nPage]
        && (ppPages[nPage][nEntity & 0xFF] & 0xFFFFF) != 0xFFFFF;
}

// emplace_or_replace for an empty component: tells the update delegates when the entity has it already, otherwise
// adds it and tells the construct delegates.
// 0x00000001404F9610
void sub_00000001404F9610(void* pRegistry, unsigned int nEntity)
{
    Pool_140525B20* pPool = (&((Registry_140525B20*)pRegistry)->Assure());
    if (Contains_1404F9610(pPool, nEntity))
    {
        Delegate_1404F9610* pEnd = pPool->pUpdateEnd;
        for (Delegate_1404F9610* pDelegate = pPool->pUpdateBegin; pDelegate != pEnd; ++pDelegate)
            pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    }
    else
    {
        sub_00000001404CAC50(pPool, nEntity);
        Delegate_1404F9610* pEnd = pPool->pConstructEnd;
        for (Delegate_1404F9610* pDelegate = pPool->pConstructBegin; pDelegate != pEnd; ++pDelegate)
            pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    }
}
