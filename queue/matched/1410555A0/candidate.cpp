// iblis: std:c++17
// Adds a shared block to a growable array: the block holds two counted references, and the array
// grows by half plus 8 when full. Returns the new index, or the shared error code.
#include <atomic>
#include <new>
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called, since it stands in for the hook
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, since it stands in for the hook
typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771CE0
// iblis: differs called the way the reallocation hook is called, since it stands in for the hook
extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern const char g_00000001416CFCD0[];   // 0x00000001416CFCD0

struct SharedRef_00000001405A5060;
struct Shared_00000001405A5060;
__declspec(noalias) void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780

inline void* Allocate_1410555A0(unsigned long long nSize, unsigned long long nAlign)
{
    if (!nSize)
        return nullptr;
    return g_0000000141CF8060 ? g_0000000141CF8060(nSize, nAlign, 0) : sub_0000000140771E50(nSize, nAlign, 0);
}

inline void* Reallocate_1410555A0(void* pMemory, unsigned long long nSize)
{
    if (!nSize)
    {
        if (pMemory)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pMemory, (int)nSize);
            else
                sub_0000000140771F10(pMemory, (int)nSize);
        }
        return nullptr;
    }
    if (g_0000000141CF8050)
        return g_0000000141CF8050(pMemory, nSize, 8, 0);
    return sub_0000000140771CE0(pMemory, nSize, 8, 0);
}

struct Place_1410555A0 {};
inline void* operator new(unsigned long long, void* pWhere, Place_1410555A0) noexcept { return pWhere; }

struct Block_1410555A0;
struct Ref_1410555A0
{
    Block_1410555A0* pBlock;                // 0x00

    Ref_1410555A0() {}
    explicit Ref_1410555A0(Block_1410555A0* p);
    Ref_1410555A0(const Ref_1410555A0& o);
    Ref_1410555A0& operator=(const Ref_1410555A0& o);
    ~Ref_1410555A0() { Release(); }
    __forceinline void Release();
};

struct Block_1410555A0
{
    const void* pVtbl;                      // 0x00
    long volatile nRefs;                    // 0x08
    int nWeaks;                             // 0x0C
    unsigned long long unk0x10;             // 0x10
    unsigned long long unk0x18;             // 0x18
    Ref_1410555A0 tRef20;                   // 0x20
    Ref_1410555A0 tRef28;                   // 0x28
    void* p30;                              // 0x30

    void Destroy(int nFlags) { (*(void (**)(void*, int))pVtbl)(this, nFlags); }

    Block_1410555A0(const Ref_1410555A0& tValue)
    {
        nRefs = 0;
        nWeaks = 0;
        pVtbl = g_00000001416CFCD0;
        unk0x10 = 0;
        unk0x18 = 0;
        new (&tRef20) Ref_1410555A0(tValue);
        tRef28.pBlock = nullptr;
        p30 = 0;
    }
};

__forceinline Ref_1410555A0::Ref_1410555A0(Block_1410555A0* p) : pBlock(p)
{
    if (pBlock)
        _InterlockedIncrement((volatile long*)&pBlock->nRefs);
}
__forceinline Ref_1410555A0::Ref_1410555A0(const Ref_1410555A0& o) : pBlock(o.pBlock)
{
    if (pBlock)
        _InterlockedIncrement((volatile long*)&pBlock->nRefs);
}
inline Ref_1410555A0& Ref_1410555A0::operator=(const Ref_1410555A0& o)
{
    sub_00000001405AD780((SharedRef_00000001405A5060*)this, (Shared_00000001405A5060*)o.pBlock);
    return *this;
}
__forceinline void Ref_1410555A0::Release()
{
    if (pBlock && (*(std::atomic<long>*)&pBlock->nRefs)-- == 1)
    {
        Block_1410555A0* pOld = pBlock;
        pOld->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pOld, 0);
        else
            sub_0000000140771F10(pOld, 0);
    }
}

struct Result_1410555A0
{
    int nValue;
    Result_1410555A0(int v) : nValue(v) {}
    Result_1410555A0(const Result_1410555A0& o) : nValue(o.nValue) {}
};

struct Array_1410555A0
{
    typedef Ref_1410555A0 Element;

    Element* pData;                         // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline bool SetCapacity(unsigned int nCount)
    {
        void* pNew = Reallocate_1410555A0(pData, (unsigned long long)nCount * sizeof(Element));
        if (!pNew)
            return false;
        pData = (Element*)pNew;
        nCapacity = nCount;
        return true;
    }

    __forceinline Result_1410555A0 Add(const Element& tValue)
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
                    return g_0000000141C48F60;
            }
            if (!SetCapacity(nGrow))
                return g_0000000141C48F60;
        }
        nSize = nIndex + 1;
        void* pSlot = &pData[nIndex];
        if (pSlot)
            new (pSlot) Element(tValue);
        return nIndex;
    }
};

struct Provider_1410555A0
{
    virtual void Slot0();
    virtual void* Slot1();
};

struct Table_1410555A0
{
    char pad0x00[0x18];
    Array_1410555A0 tArray;                 // 0x18

    Result_1410555A0 Add(const Ref_1410555A0& tKey, const Ref_1410555A0& tValue, Provider_1410555A0* pProvider);
};

inline Ref_1410555A0 Make_1410555A0(const Ref_1410555A0& tValue, Provider_1410555A0* pProvider)
{
    void* pRaw = Allocate_1410555A0(sizeof(Block_1410555A0), 8);
    if (!pRaw)
    {
        Ref_1410555A0 tNull;
        tNull.pBlock = nullptr;
        return tNull;
    }
    Block_1410555A0* pBlock = new (pRaw, Place_1410555A0()) Block_1410555A0(tValue);
    if (pProvider)
        pBlock->p30 = pProvider->Slot1();
    return Ref_1410555A0(pBlock);
}

// 0x00000001410555A0
Result_1410555A0 Table_1410555A0::Add(const Ref_1410555A0& tKey, const Ref_1410555A0& tValue, Provider_1410555A0* pProvider)
{
    Ref_1410555A0 tBlock = Make_1410555A0(tValue, pProvider);
    if (!tBlock.pBlock)
        return g_0000000141C48F60;
    tBlock.pBlock->tRef28 = tKey;
    return tArray.Add(tBlock);
}
