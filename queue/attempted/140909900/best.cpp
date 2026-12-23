struct Registry_140909900;

struct Listener_140909900
{
    void (*pfnCall)(void* pContext, Registry_140909900* pRegistry, unsigned int nEntity);
    void* pContext;
};

struct PackedVector_140909900
{
    unsigned int* pBegin;
    unsigned int* pEnd;

    unsigned int& back() { return pEnd[-1]; }
    unsigned int& operator[](unsigned long long n) { return pBegin[n]; }
    void pop_back() { --pEnd; }
};

struct Storage_140909900
{
    virtual void Slot0();
    virtual void SwapAndPop(unsigned int nPosition);
    unsigned int** ppSparse;                    // 0x08
    char aUnk10[0x10];
    PackedVector_140909900 tPacked;             // 0x20
    char aUnk30[0x38];
    Listener_140909900* pListenersBegin;        // 0x68
    Listener_140909900* pListenersEnd;          // 0x70
};

Storage_140909900* Assure(Registry_140909900* pRegistry);   // 0x00000001405A7C50
// iblis: differs same accessor call with opaque pointer view; the verified prototype names the registry type.

struct Registry_1405A7C50;
struct Component_140909A50;
Component_140909A50* sub_0000000140909A50(Registry_1405A7C50* pRegistry, unsigned int nEntity);   // 0x0000000140909A50
struct System_140909900;
struct Argument_140909900;
bool sub_00000001409030F0(System_140909900* pSystem, unsigned int nEntity, Argument_140909900* pArgument, Component_140909A50* pComponent);   // 0x00000001409030F0

struct Pair_140909900
{
    unsigned int nKey;                      // 0x00
    unsigned int nEntity;                   // 0x04
};
struct Pairs_140909900
{
    char pad00[8];
    Registry_140909900* pRegistry;          // 0x08
    Pair_140909900* pData;                  // 0x10
    unsigned long long nSize;               // 0x18

    Pair_140909900* begin() { return pData; }
    Pair_140909900* end() { return pData + nSize; }
    // Looks from the hint on, then from the start.
    Pair_140909900* Find(unsigned int nKey, Pair_140909900* pHint)
    {
        Pair_140909900* p = pHint;
        for (Pair_140909900* const pEnd = end(); p != pEnd; ++p)
        {
            if (p->nKey == nKey)
                return p;
        }
        p = begin();
        for (; p != pHint; ++p)
        {
            if (p->nKey == nKey)
                return p;
        }
        p = end();
        return p;
    }
};
struct Visitor_140909900
{
    Pairs_140909900* pPairs;                // 0x00
    Pair_140909900** ppHint;                // 0x08
    System_140909900* pSystem;              // 0x10

    void sub_0000000140909900(unsigned int nKey, Argument_140909900* pArgument);
};

inline void Remove(Registry_140909900* pRegistry, unsigned int nEntity)
{
    Storage_140909900* pStorage = Assure(pRegistry);
    Listener_140909900* pEnd = pStorage->pListenersEnd;
    for (Listener_140909900* p = pStorage->pListenersBegin; p != pEnd; ++p)
        p->pfnCall(p->pContext, pRegistry, nEntity);
    unsigned int* pSlot = &pStorage->ppSparse[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
    unsigned int nPosition = *pSlot;
    unsigned int nLast = pStorage->tPacked.back();
    pStorage->ppSparse[(nLast >> 8) & 0xFFF][nLast & 0xFF] = nPosition;
    pStorage->tPacked[nPosition] = nLast;
    *pSlot = 0xFFFFF;
    pStorage->tPacked.pop_back();
    pStorage->SwapAndPop(nPosition);
}

// Updates the entity that a key stands for, and removes its component when the update asks for that.
// 0x0000000140909900
void Visitor_140909900::sub_0000000140909900(unsigned int nKey, Argument_140909900* pArgument)
{
    Pair_140909900* pFound = pPairs->Find(nKey, *ppHint);
    if (pFound != pPairs->end())
    {
        *ppHint = pFound;
        const unsigned int nEntity = pFound->nEntity;
        if (!sub_00000001409030F0(pSystem, nEntity, pArgument, sub_0000000140909A50((Registry_1405A7C50*)pPairs->pRegistry, nEntity)))
            Remove(pPairs->pRegistry, nEntity);
    }
}
