#include <intrin.h>
#include <new>
#include <atomic>

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x140772820, 0x140797890)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Place {};
inline void* operator new(unsigned long long, void* pWhere, Place) noexcept { return pWhere; }

inline void* Alloc_1407754B0(unsigned long long nSize, unsigned long long nAlign)
{
    if (nSize == 0)
        return nullptr;
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}
inline void Free_1407754B0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}
// The characters of a shared text, after their count and length.
struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[16];                         // 0x20: the characters, or the address of them

    __forceinline char* Data()
    {
        char* sz = aText;
        if (nLength >= 0)
            return sz;
        return *(char**)sz;
    }
    __forceinline void AddRef() { ++*(std::atomic<int>*)&nRefs; }
    __forceinline void Release()
    {
        if ((*(std::atomic<int>*)&nRefs)-- == 1)
        {
            Destroy(0);
            Free_1407754B0(this);
        }
    }
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
__declspec(noalias) void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
struct NoInit_1407754B0 {};
struct Ref_1407754B0 : SharedRef_00000001405A5060
{
    __forceinline Ref_1407754B0() { pShared = nullptr; }
    __forceinline Ref_1407754B0(Shared_00000001405A5060* p) { pShared = p; if (p) p->AddRef(); }
    __forceinline Ref_1407754B0(const Ref_1407754B0& t)
    {
        pShared = t.pShared; if (pShared) pShared->AddRef();
    }
    __forceinline Ref_1407754B0(NoInit_1407754B0) {}
    // Assigns by value: the parameter carries the old text away.
    __forceinline void Take(Ref_1407754B0 t)
    {
        Shared_00000001405A5060* const pOld = pShared;
        pShared = t.pShared;
        t.pShared = pOld;
        sub_00000001405AD780(&t, nullptr);
        t.Leave();
        t.pShared = nullptr;
    }
    __forceinline void Swap(Ref_1407754B0& t)
    {
        Shared_00000001405A5060* const pOld = pShared;
        pShared = t.pShared;
        t.pShared = pOld;
        sub_00000001405AD780(&t, nullptr);
    }
    __forceinline void Leave()
    {
        if (pShared && (*(std::atomic<int>*)&pShared->nRefs)-- == 1)
        {
            Shared_00000001405A5060* const p = pShared;
            p->Destroy(0);
            Free_1407754B0(p);
        }
    }
    __forceinline void Drop() { Shared_00000001405A5060* const p = pShared; if (p) p->Release(); pShared = nullptr; }
    __forceinline ~Ref_1407754B0() { Leave(); 
}
};

extern Shared_00000001405A5060* g_0000000141D3AF48;   // 0x0000000141D3AF48
struct Buffers_140775A90;
void sub_0000000140775EE0(Buffers_140775A90* pBuffers);   // 0x0000000140775EE0
struct Array_140775B00;
bool sub_140775B00(Array_140775B00* pArray, unsigned int nEntries);   // 0x0000000140775B00

struct Entry_1407754B0
{
    Ref_1407754B0 tShared;              // 0x00
    unsigned int nValue;        // 0x08

    __forceinline Entry_1407754B0(const Ref_1407754B0& t, unsigned int n) : tShared(t), nValue(n) {}
    __forceinline Entry_1407754B0(Shared_00000001405A5060* t, unsigned int n) : tShared(t), nValue(n) {}
    __forceinline void Take(Entry_1407754B0& t)
    {
        Shared_00000001405A5060* const pNew = t.tShared.pShared;
        t.tShared.pShared = tShared.pShared;
        tShared.pShared = pNew;
        sub_00000001405AD780(&t.tShared, nullptr);
        nValue = t.nValue;
    }
};
struct Pool_1407754B0
{
    Entry_1407754B0** ppBlocks;         // 0x00
    void* pExtra;               // 0x08
    unsigned int nBlocks;       // 0x10
    unsigned int nCapacity;     // 0x14
};
// non-original: stands in for inlined code with byte storage that the compiler drops again.
__forceinline void DroppedBuffer_1407754B0(int n) { char aBuffer[16]; aBuffer[n & 15] = 0; }
struct Names_1407754B0
{
    void* pUnknown;             // 0x00
    void* pTable;               // 0x08
    unsigned long long nTable;  // 0x10
    Pool_1407754B0 tPool;               // 0x18
    long volatile nNext;        // 0x30

    Names_1407754B0();
};

// Makes an empty table of names whose first entry is the empty text.
// 0x00000001407754B0
Names_1407754B0::Names_1407754B0()
    : pUnknown(nullptr), pTable(nullptr), nTable(0)
{
    tPool.ppBlocks = nullptr;
    tPool.pExtra = nullptr;
    tPool.nBlocks = 0;
    tPool.nCapacity = 0;
    nNext = 0;
    if (pTable)
    {
        Free_1407754B0(pTable);
        pTable = nullptr;
    }
    nTable = 0;
    sub_0000000140775EE0(reinterpret_cast<Buffers_140775A90*>(&tPool));
    sub_140775B00(reinterpret_cast<Array_140775B00*>(&tPool), 1);
    {
        Entry_1407754B0 tNew(Ref_1407754B0(*reinterpret_cast<Ref_1407754B0*>(&g_0000000141D3AF48)), 0);
        tPool.ppBlocks[0][0].Take(tNew);
    }
    _InterlockedExchange(&nNext, 1);
}
