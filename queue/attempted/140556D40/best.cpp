#include <new>

struct Delegate_140556D40
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

struct Map_140545710;
void sub_0000000140545710(Map_140545710* pMap);   // 0x0000000140545710

// The component: an empty chained hash map with 8 buckets and a maximum load of 1.
struct Component_140556D40
{
    unsigned long long nBuckets;            // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    Component_140556D40()
    {
        fMaxLoad = 1.0f;
        nBuckets = 8;
        nSize = 0;
        ppBuckets = nullptr;
    }
    Component_140556D40(Component_140556D40&& other)
    {
        unsigned long long nOtherBuckets = other.nBuckets;
        float fOtherMaxLoad = other.fMaxLoad;
        unsigned long long nOtherSize = other.nSize;
        void** ppOtherBuckets = other.ppBuckets;
        nBuckets = nOtherBuckets;
        fMaxLoad = fOtherMaxLoad;
        nSize = nOtherSize;
        ppBuckets = ppOtherBuckets;
        other.nSize = 0;
        other.ppBuckets = nullptr;
    }
    ~Component_140556D40()
    {
        sub_0000000140545710((Map_140545710*)this);
    }
};

struct Payload_140556D40
{
    Component_140556D40* pBegin;            // 0x00
    Component_140556D40* pEnd;              // 0x08
    Component_140556D40* pCapacity;         // 0x10
};

// iblis: differs the vector's _Emplace_reallocate, declared here on the component's payload
Component_140556D40* sub_00000001405B6700(Payload_140556D40* pPayload, Component_140556D40* pWhere, Component_140556D40* pValue);   // 0x00000001405B6700

// Paged sparse set of the component, with its packed values and the construct delegates.
struct Pool_140556D40
{
    char _unk0x00[0x8];
    unsigned int** ppPages;                 // 0x08
    unsigned int** ppPagesEnd;              // 0x10
    char _unk0x18[0x38 - 0x18];
    Payload_140556D40 tPayload;             // 0x38
    Delegate_140556D40* pConstructBegin;    // 0x50
    Delegate_140556D40* pConstructEnd;      // 0x58
};

struct Pool_1405922D0;
struct Registry_1405922D0
{
    Pool_1405922D0& sub_000000014058E5E0();   // 0x000000014058E5E0
};

// iblis: differs the sparse-set insert the other unit declared on its notifier view; this unit sees the whole pool
void sub_00000001405394F0(Pool_140556D40* pPool, int nEntity);   // 0x00000001405394F0

static __forceinline bool Contains_140556D40(Pool_140556D40* pPool, unsigned int nEntity)
{
    unsigned long long nPage = (nEntity >> 8) & 0xFFF;
    unsigned int** ppPages = pPool->ppPages;
    return nPage < (unsigned long long)(pPool->ppPagesEnd - ppPages) && ppPages[nPage]
        && (ppPages[nPage][nEntity & 0xFF] & 0xFFFFF) != 0xFFFFF;
}

// get_or_emplace for the component: the entity's component, added with its default value and announced to the
// construct delegates when the entity has none yet.
// 0x0000000140556D40
Component_140556D40* sub_0000000140556D40(Registry_1405922D0* pRegistry, unsigned int nEntity)
{
    Pool_140556D40* pPool = (Pool_140556D40*)&pRegistry->sub_000000014058E5E0();
    if (Contains_140556D40(pPool, nEntity))
        return &pPool->tPayload.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];

    {
        Component_140556D40 tValue;
        Payload_140556D40* pPayload = &pPool->tPayload;
        if (pPayload->pEnd != pPayload->pCapacity)
        {
            new (pPayload->pEnd) Component_140556D40(static_cast<Component_140556D40&&>(tValue));
            ++pPayload->pEnd;
        }
        else
        {
            sub_00000001405B6700(pPayload, pPayload->pEnd, &tValue);
        }
    }
    sub_00000001405394F0(pPool, nEntity);
    Delegate_140556D40* pEnd = pPool->pConstructEnd;
    for (Delegate_140556D40* pDelegate = pPool->pConstructBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tPayload.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
