// iblis: std:c++17

static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
template<class T> struct ArgClass_E { T n; __forceinline ArgClass_E(const ArgClass_E& o) : n(o.n) {} };
template<class T> __forceinline T ArgCopy_E(const T& r) { return ArgClass_E<T>((const ArgClass_E<T>&)r).n; }
template<class T> __forceinline T ArgValue_E(T v) { return v; }
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
template<class T> __forceinline T SampleA_E(const T& r) { const T n = r; _ReadWriteBarrier(); return n; }
template<class T> __forceinline T SampleB_E(const T& r) { _ReadWriteBarrier(); return r; }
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
Component_140909A50* sub_0000000140909A50(Registry_1405A7C50* pRegistry, Par_E<unsigned int> nEntity);   // 0x0000000140909A50
// iblis: differs the argument is passed as a small class
struct System_140909900;
struct Argument_140909900;
bool sub_00000001409030F0(System_140909900* pSystem, unsigned int nEntity, Argument_140909900* pArgument, Component_140909A50* pComponent);   // 0x00000001409030F0

struct Pair_140909900
{
    unsigned int nKey;                      // 0x00
    unsigned int nEntity;                   // 0x04
};
struct Span_140909900
{
    Pair_140909900* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    Pair_140909900* begin() const { return pData; }
    Pair_140909900* end() const { return pData + nSize; }
};
struct Pairs_140909900
{
    char pad00[8];
    Registry_140909900* pRegistry;          // 0x08
    Span_140909900 tData;                   // 0x10

    Pair_140909900* begin() { return tData.begin(); }
    Pair_140909900* end() { return tData.end(); }
    // Looks from the hint on, then from the start.
    Pair_140909900* Find(unsigned int nKey, Pair_140909900* pHint)
    {

        Pair_140909900* p = pHint;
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
    unsigned long long const nPosition = *pSlot;
    unsigned int const nLast = pStorage->tPacked.back();
    for (int nNone = 0; nNone < 0; ++nNone) {}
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
    Pairs_140909900& tPairs = *pPairs;
    Pair_140909900*& pHint = *ppHint;
    struct Found
    {
        Pair_140909900* p;
    } tFound;
    tFound.p = tPairs.Find(nKey, pHint);
    Pair_140909900*& pFound = tFound.p;
    if (pFound != tPairs.end())
    {
        pHint = pFound;
        const unsigned int nEntity = pFound->nEntity;
        if (!sub_00000001409030F0(pSystem, nEntity, pArgument, sub_0000000140909A50((Registry_1405A7C50*)pPairs->pRegistry, nEntity)))
            Remove(pPairs->pRegistry, nEntity);
    }
}
