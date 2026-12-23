// iblis: std:c++17
// Adds a shared block to a growable array: the block holds two counted references, and the array
// grows by half plus 8 when full. Returns the new index, or the shared error code.
#include <atomic>
#include <new>
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called, since it stands in for the hook
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, since it stands in for the hook
typedef void* (*Realloc_0000000141041C90)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000141041C90 g_0000000141DE7260;   // 0x0000000141DE7260
void* sub_00000001407E2E00(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2E00
// iblis: differs called the way the reallocation hook is called, since it stands in for the hook
extern int g_0000000141D38140;   // 0x0000000141D38140
extern const char g_00000001417BD2B0[];   // 0x00000001417BD2B0

struct SharedRef_0000000140614050;
struct Shared_0000000140614050;
__declspec(noalias) void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

inline void* Allocate_1410D96D0(unsigned long long nSize, unsigned long long nAlign)
{
    if (!nSize)
        return nullptr;
    return g_0000000141DE7268 ? g_0000000141DE7268(nSize, nAlign, 0) : sub_00000001407E2F70(nSize, nAlign, 0);
}

inline void* Reallocate_1410D96D0(void* pMemory, unsigned long long nSize)
{
    if (!nSize)
    {
        if (pMemory)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pMemory, (int)nSize);
            else
                sub_00000001407E3030(pMemory, (int)nSize);
        }
        return nullptr;
    }
    if (g_0000000141DE7260)
        return g_0000000141DE7260(pMemory, nSize, 8, 0);
    return sub_00000001407E2E00(pMemory, nSize, 8, 0);
}

struct Place_1410D96D0 {};
inline void* operator new(unsigned long long, void* pWhere, Place_1410D96D0) noexcept { return pWhere; }

struct Block_1410D96D0;
struct Ref_1410D96D0
{
    Block_1410D96D0* pBlock;                // 0x00

    Ref_1410D96D0() {}
    explicit Ref_1410D96D0(Block_1410D96D0* p);
    Ref_1410D96D0(const Ref_1410D96D0& o);
    Ref_1410D96D0& operator=(const Ref_1410D96D0& o);
    ~Ref_1410D96D0() { Release(); }
    __forceinline void Release();
};

struct Block_1410D96D0
{
    const void* pVtbl;                      // 0x00
    long volatile nRefs;                    // 0x08
    int nWeaks;                             // 0x0C
    unsigned long long unk0x10;             // 0x10
    unsigned long long unk0x18;             // 0x18
    Ref_1410D96D0 tRef20;                   // 0x20
    Ref_1410D96D0 tRef28;                   // 0x28
    void* p30;                              // 0x30

    void Destroy(int nFlags) { (*(void (**)(void*, int))pVtbl)(this, nFlags); }

    Block_1410D96D0(const Ref_1410D96D0& tValue)
    {
        nRefs = 0;
        nWeaks = 0;
        pVtbl = g_00000001417BD2B0;
        unk0x10 = 0;
        unk0x18 = 0;
        new (&tRef20) Ref_1410D96D0(tValue);
        tRef28.pBlock = nullptr;
        p30 = 0;
    }
};

__forceinline Ref_1410D96D0::Ref_1410D96D0(Block_1410D96D0* p) : pBlock(p)
{
    if (pBlock)
        _InterlockedIncrement((volatile long*)&pBlock->nRefs);
}
__forceinline Ref_1410D96D0::Ref_1410D96D0(const Ref_1410D96D0& o) : pBlock(o.pBlock)
{
    if (pBlock)
        _InterlockedIncrement((volatile long*)&pBlock->nRefs);
}
inline Ref_1410D96D0& Ref_1410D96D0::operator=(const Ref_1410D96D0& o)
{
    sub_000000014061D0E0((SharedRef_0000000140614050*)this, (Shared_0000000140614050*)o.pBlock);
    return *this;
}
__forceinline void Ref_1410D96D0::Release()
{
    if (pBlock && (*(std::atomic<long>*)&pBlock->nRefs)-- == 1)
    {
        Block_1410D96D0* pOld = pBlock;
        pOld->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pOld, 0);
        else
            sub_00000001407E3030(pOld, 0);
    }
}

struct Result_1410D96D0
{
    int nValue;
    Result_1410D96D0(int v) : nValue(v) {}
    Result_1410D96D0(const Result_1410D96D0& o) : nValue(o.nValue) {}
};

struct Array_1410D96D0
{
    typedef Ref_1410D96D0 Element;

    Element* pData;                         // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline bool SetCapacity(unsigned int nCount)
    {
        void* pNew = Reallocate_1410D96D0(pData, (unsigned long long)nCount * sizeof(Element));
        if (!pNew)
            return false;
        pData = (Element*)pNew;
        nCapacity = nCount;
        return true;
    }

    __forceinline Result_1410D96D0 Add(const Element& tValue)
    {
        unsigned int nIndex = nSize;
        if (nIndex >= nCapacity)
        {
            unsigned int nNewSize = nIndex + 1;
            unsigned int nGrow;
            if (!nNewSize)
                nGrow = nNewSize + 8;
            else
            {
                nGrow = nNewSize + 8 + (nNewSize >> 1);
                if (nGrow < nNewSize)
                    return g_0000000141D38140;
            }
            if (!SetCapacity(nGrow))
                return g_0000000141D38140;
        }
        nSize = nIndex + 1;
        void* pSlot = &pData[nIndex];
        if (pSlot)
            new (pSlot) Element(tValue);
        return nIndex;
    }
};

struct Table_1410D96D0
{
    char pad0x00[0x18];
    Array_1410D96D0 tArray;                 // 0x18

    Result_1410D96D0 Add(const Ref_1410D96D0& tKey, const Ref_1410D96D0& tValue);
};

inline Ref_1410D96D0 Make_1410D96D0(const Ref_1410D96D0& tValue)
{
    void* pRaw = Allocate_1410D96D0(sizeof(Block_1410D96D0), 8);
    if (!pRaw)
    {
        Ref_1410D96D0 tNull;
        tNull.pBlock = nullptr;
        return tNull;
    }
    return Ref_1410D96D0(new (pRaw, Place_1410D96D0()) Block_1410D96D0(tValue));
}

// 0x00000001410D96D0
Result_1410D96D0 Table_1410D96D0::Add(const Ref_1410D96D0& tKey, const Ref_1410D96D0& tValue)
{
    Ref_1410D96D0 tBlock = Make_1410D96D0(tValue);
    if (!tBlock.pBlock)
        return g_0000000141D38140;
    tBlock.pBlock->tRef28 = tKey;
    return tArray.Add(tBlock);
}
