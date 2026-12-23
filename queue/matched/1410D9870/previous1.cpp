// iblis: std:c++17
// Adds a shared block to a growable array: the block holds two counted references, and the array
// grows by half plus 8 when full. Returns the new index, or the shared error code.
#include <atomic>
#include <new>
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_1410D9870)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1410D9870 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called, since it stands in for the hook
typedef void (*Free_1410D9870)(void* pMemory, int nFlags);
extern Free_1410D9870 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, since it stands in for the hook
typedef void* (*Realloc_1410D9870)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_1410D9870 g_0000000141DE7260;   // 0x0000000141DE7260
void* sub_00000001407E2E00(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2E00
// iblis: differs called the way the reallocation hook is called, since it stands in for the hook
extern int g_0000000141D38140;   // 0x0000000141D38140
extern const char g_00000001417BD2B0[];   // 0x00000001417BD2B0

struct SharedRef_0000000140614050;
struct Shared_0000000140614050;
__declspec(noalias) void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

inline void* Allocate_1410D9870(unsigned long long nSize, unsigned long long nAlign)
{
    if (!nSize)
        return nullptr;
    return g_0000000141DE7268 ? g_0000000141DE7268(nSize, nAlign, 0) : sub_00000001407E2F70(nSize, nAlign, 0);
}

inline void* Reallocate_1410D9870(void* pMemory, unsigned long long nSize)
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

struct Place_1410D9870 {};
inline void* operator new(unsigned long long, void* pWhere, Place_1410D9870) noexcept { return pWhere; }

struct Block_1410D9870;
struct Ref_1410D9870
{
    Block_1410D9870* pBlock;                // 0x00

    Ref_1410D9870() {}
    explicit Ref_1410D9870(Block_1410D9870* p);
    Ref_1410D9870(const Ref_1410D9870& o);
    Ref_1410D9870& operator=(const Ref_1410D9870& o);
    ~Ref_1410D9870() { Release(); }
    __forceinline void Release();
};

struct Block_1410D9870
{
    const void* pVtbl;                      // 0x00
    long volatile nRefs;                    // 0x08
    int nWeaks;                             // 0x0C
    unsigned long long unk0x10;             // 0x10
    unsigned long long unk0x18;             // 0x18
    Ref_1410D9870 tRef20;                   // 0x20
    Ref_1410D9870 tRef28;                   // 0x28
    void* p30;                              // 0x30

    void Destroy(int nFlags) { (*(void (**)(void*, int))pVtbl)(this, nFlags); }

    Block_1410D9870(const Ref_1410D9870& tValue)
    {
        nRefs = 0;
        nWeaks = 0;
        pVtbl = g_00000001417BD2B0;
        unk0x10 = 0;
        unk0x18 = 0;
        new (&tRef20) Ref_1410D9870(tValue);
        tRef28.pBlock = nullptr;
        p30 = 0;
    }
};

__forceinline Ref_1410D9870::Ref_1410D9870(Block_1410D9870* p) : pBlock(p)
{
    if (pBlock)
        _InterlockedIncrement((volatile long*)&pBlock->nRefs);
}
__forceinline Ref_1410D9870::Ref_1410D9870(const Ref_1410D9870& o) : pBlock(o.pBlock)
{
    if (pBlock)
        _InterlockedIncrement((volatile long*)&pBlock->nRefs);
}
inline Ref_1410D9870& Ref_1410D9870::operator=(const Ref_1410D9870& o)
{
    sub_000000014061D0E0((SharedRef_0000000140614050*)this, (Shared_0000000140614050*)o.pBlock);
    return *this;
}
__forceinline void Ref_1410D9870::Release()
{
    if (pBlock && (*(std::atomic<long>*)&pBlock->nRefs)-- == 1)
    {
        Block_1410D9870* pOld = pBlock;
        pOld->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pOld, 0);
        else
            sub_00000001407E3030(pOld, 0);
    }
}

struct Result_1410D9870
{
    int nValue;
    Result_1410D9870(int v) : nValue(v) {}
    Result_1410D9870(const Result_1410D9870& o) : nValue(o.nValue) {}
};

struct Array_1410D9870
{
    typedef Ref_1410D9870 Element;

    Element* pData;                         // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline bool SetCapacity(unsigned int nCount)
    {
        void* pNew = Reallocate_1410D9870(pData, (unsigned long long)nCount * sizeof(Element));
        if (!pNew)
            return false;
        pData = (Element*)pNew;
        nCapacity = nCount;
        return true;
    }

    __forceinline Result_1410D9870 Add(const Element& tValue)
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

struct Provider_1410D9870
{
    virtual void Slot0();
    virtual void* Slot1();
};

struct Table_1410D9870
{
    char pad0x00[0x18];
    Array_1410D9870 tArray;                 // 0x18

    Result_1410D9870 Add(const Ref_1410D9870& tKey, const Ref_1410D9870& tValue, Provider_1410D9870* pProvider);
};

inline Ref_1410D9870 Make_1410D9870(const Ref_1410D9870& tValue, Provider_1410D9870* pProvider)
{
    void* pRaw = Allocate_1410D9870(sizeof(Block_1410D9870), 8);
    if (!pRaw)
    {
        Ref_1410D9870 tNull;
        tNull.pBlock = nullptr;
        return tNull;
    }
    Block_1410D9870* pBlock = new (pRaw, Place_1410D9870()) Block_1410D9870(tValue);
    if (pProvider)
        pBlock->p30 = pProvider->Slot1();
    return Ref_1410D9870(pBlock);
}

// 0x00000001410D9870
Result_1410D9870 Table_1410D9870::Add(const Ref_1410D9870& tKey, const Ref_1410D9870& tValue, Provider_1410D9870* pProvider)
{
    Ref_1410D9870 tBlock = Make_1410D9870(tValue, pProvider);
    if (!tBlock.pBlock)
        return g_0000000141D38140;
    tBlock.pBlock->tRef28 = tKey;
    return tArray.Add(tBlock);
}
