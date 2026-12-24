// iblis: std:c++17

static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
struct Registry_1408982E0;

struct Listener_1408982E0
{
    void (*pfnCall)(void* pContext, Registry_1408982E0* pRegistry, unsigned int nEntity);
    void* pContext;
};

struct PackedVector_1408982E0
{
    unsigned int* pBegin;
    unsigned int* pEnd;

    unsigned int& back() { return pEnd[-1]; }
    unsigned int& operator[](unsigned long long n) { return pBegin[n]; }
    void pop_back() { --pEnd; }
};

struct Storage_1408982E0
{
    virtual void Slot0();
    virtual void SwapAndPop(unsigned int nPosition);
    unsigned int** ppSparse;                    // 0x08
    char aUnk10[0x10];
    PackedVector_1408982E0 tPacked;             // 0x20
    char aUnk30[0x38];
    Listener_1408982E0* pListenersBegin;        // 0x68
    Listener_1408982E0* pListenersEnd;          // 0x70
};

Storage_1408982E0* Assure(Registry_1408982E0* pRegistry);   // 0x0000000140539320
// iblis: differs same accessor call with opaque pointer view; the verified prototype names the registry type.

struct Registry_140539320;
struct Component_140898430;
Component_140898430* sub_0000000140898430(Registry_140539320* pRegistry, Par_E<unsigned int> nEntity);   // 0x0000000140898430
// iblis: differs the argument is passed as a small class
struct System_1408982E0;
struct Argument_1408982E0;
bool sub_0000000140891B50(System_1408982E0* pSystem, unsigned int nEntity, Argument_1408982E0* pArgument, Component_140898430* pComponent);   // 0x0000000140891B50

struct Pair_1408982E0
{
    unsigned int nKey;                      // 0x00
    unsigned int nEntity;                   // 0x04
};
struct Span_1408982E0
{
    Pair_1408982E0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    Pair_1408982E0* begin() const { return pData; }
    Pair_1408982E0* end() const { return pData + nSize; }
};
struct Pairs_1408982E0
{
    char pad00[8];
    Registry_1408982E0* pRegistry;          // 0x08
    Span_1408982E0 tData;                   // 0x10

    Pair_1408982E0* begin() { return tData.begin(); }
    Pair_1408982E0* end() { return tData.end(); }
    // Looks from the hint on, then from the start.
    Pair_1408982E0* Find(unsigned int nKey, Pair_1408982E0* pHint)
    {

        Pair_1408982E0* p = pHint;
        { ; if ( p != end()) do
        {
            if (p->nKey == nKey)
                return p;
             ++p;
        } while ( p != end()); }
        p = begin();
        { ; while ( p != pHint)
        {
            
            if (p->nKey == nKey)
                return p;
             ++p;
        } }
        p = end();
        return p;
    }
};
struct Visitor_1408982E0
{
    Pairs_1408982E0* pPairs;                // 0x00
    Pair_1408982E0** ppHint;                // 0x08
    System_1408982E0* pSystem;              // 0x10

    void sub_00000001408982E0(unsigned int nKey, Argument_1408982E0* pArgument);
};

inline void Remove(Registry_1408982E0* pRegistry, unsigned int nEntity)
{
    Storage_1408982E0* pStorage = Assure(pRegistry);
    Listener_1408982E0* pEnd = pStorage->pListenersEnd;
    for (Listener_1408982E0* p = pStorage->pListenersBegin; p != pEnd; ++p)
        p->pfnCall(p->pContext, pRegistry, nEntity);
    unsigned int* pSlot = &pStorage->ppSparse[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
    unsigned long long const nPosition = *pSlot;
    unsigned int const nLast = pStorage->tPacked.back();
    // non-original: an empty loop, only steers which registers the compiler hands out.
    for (int nNone = 0; nNone < 0; ++nNone) {}
    pStorage->ppSparse[(nLast >> 8) & 0xFFF][nLast & 0xFF] = nPosition;
    pStorage->tPacked[nPosition] = nLast;
    *pSlot = 0xFFFFF;
    pStorage->tPacked.pop_back();
    pStorage->SwapAndPop(nPosition);
}

// Updates the entity that a key stands for, and removes its component when the update asks for that.
// 0x00000001408982E0
void Visitor_1408982E0::sub_00000001408982E0(unsigned int nKey, Argument_1408982E0* pArgument)
{
    Pairs_1408982E0& tPairs = *pPairs;
    Pair_1408982E0*& pHint = *ppHint;
    struct Found
    {
        Pair_1408982E0* p;
    } tFound;
    tFound.p = tPairs.Find(nKey, pHint);
    Pair_1408982E0*& pFound = tFound.p;
    if (pFound != tPairs.end())
    {
        pHint = pFound;
        const unsigned int nEntity = pFound->nEntity;
        if (!sub_0000000140891B50(pSystem, nEntity, pArgument, sub_0000000140898430((Registry_140539320*)pPairs->pRegistry, nEntity)))
            Remove(pPairs->pRegistry, nEntity);
    }
}
