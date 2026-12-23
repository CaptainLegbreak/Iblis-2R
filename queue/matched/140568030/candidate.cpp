struct Delegate_140568030
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

// Paged sparse set of an empty component: no values, only the entities and the construct and update delegates.
struct Pool_140594450
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    unsigned int** ppPagesEnd;          // 0x10
    char _unk0x18[0x38 - 0x18];
    Delegate_140568030* pConstructBegin;    // 0x38
    Delegate_140568030* pConstructEnd;      // 0x40
    char _unk0x48[0x68 - 0x48];
    Delegate_140568030* pUpdateBegin;       // 0x68
    Delegate_140568030* pUpdateEnd;         // 0x70
};

struct Registry_140594450
{
    Pool_140594450& Assure();   // 0x0000000140594450
};
void sub_00000001405394F0(Pool_140594450* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert the other unit declared on its notifier view; this unit sees the whole pool

static __forceinline bool Contains_140568030(Pool_140594450* pPool, unsigned int nEntity)
{
    unsigned long long nPage = (nEntity >> 8) & 0xFFF;
    unsigned int** ppPages = pPool->ppPages;
    return nPage < (unsigned long long)(pPool->ppPagesEnd - ppPages) && ppPages[nPage]
        && (ppPages[nPage][nEntity & 0xFF] & 0xFFFFF) != 0xFFFFF;
}

// emplace_or_replace for an empty component: tells the update delegates when the entity has it already, otherwise
// adds it and tells the construct delegates.
// 0x0000000140568030
void sub_0000000140568030(void* pRegistry, unsigned int nEntity)
{
    Pool_140594450* pPool = (&((Registry_140594450*)pRegistry)->Assure());
    if (Contains_140568030(pPool, nEntity))
    {
        Delegate_140568030* pEnd = pPool->pUpdateEnd;
        for (Delegate_140568030* pDelegate = pPool->pUpdateBegin; pDelegate != pEnd; ++pDelegate)
            pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    }
    else
    {
        sub_00000001405394F0(pPool, nEntity);
        Delegate_140568030* pEnd = pPool->pConstructEnd;
        for (Delegate_140568030* pDelegate = pPool->pConstructBegin; pDelegate != pEnd; ++pDelegate)
            pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    }
}
