// iblis: std:c++17
#include <atomic>
#include <string.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
typedef void* (*Alloc_140771E50)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Alloc_140771E50 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called, with the size, the alignment and the flags, since it stands in for the hook

// Something counted: the original changes the count with lock inc and lock xadd on [p+8].
struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                     // 0x08
    int n0C;                                // 0x0C

    __forceinline void AddRef() { ++*(std::atomic<int>*)&nRefs; }
    __forceinline void Release()
    {
        if ((*(std::atomic<int>*)&nRefs)-- == 1)
        {
            Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(this, 0);
            else
                sub_0000000140771F10(this, 0);
        }
    }
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780

struct Ref_14077A1D0
{
    Shared_00000001405A5060* p;             // 0x00

    __forceinline Ref_14077A1D0() : p(nullptr) {}
    __forceinline Ref_14077A1D0(const Ref_14077A1D0& t) : p(t.p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_14077A1D0& operator=(Ref_14077A1D0&& t)
    {
        Shared_00000001405A5060* pOld = p;
        p = t.p;
        t.p = pOld;
        sub_00000001405AD780(reinterpret_cast<SharedRef_00000001405A5060*>(&t), nullptr);
        return *this;
    }
    __forceinline ~Ref_14077A1D0()
    {
        if (p)
            p->Release();
    }
};

struct Config_14077A1D0
{
    char _unk0x00[0x58];
    Ref_14077A1D0 (*pfMake)();              // 0x58
    char _unk0x60[0x10];
    const int* pIds;                        // 0x70
    unsigned int nIds;                      // 0x78
    int n7C;                                // 0x7C
    int n80;                                // 0x80
};

struct Settings_141CFAF00
{
    int n00;                                // 0x00
    unsigned int nIds;                      // 0x04
    int* pIds;                              // 0x08
    int n10;                                // 0x10
};
extern Settings_141CFAF00 g_0000000141CFAF00;   // 0x0000000141CFAF00
extern Shared_00000001405A5060* g_0000000141D3BC28;   // 0x0000000141D3BC28
// iblis: differs the same object, seen through the types this unit names
void sub_000000014077F310(Ref_14077A1D0 tNew);   // 0x000000014077F310

__forceinline void* Allocate_14077A1D0(unsigned long long nSize)
{
    if (nSize == 0)
        return nullptr;
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, 8, 0);
    return sub_0000000140771E50(nSize, 8, 0);
}

// 0x000000014077A1D0
// Takes over the settings that a caller gives: a copy of its list of ids, two numbers, and the object that its maker returns.
bool sub_000000014077A1D0(void* pUnused, const Config_14077A1D0* pConfig)
{
    int* pIds = nullptr;
    if (pConfig->nIds)
    {
        pIds = (int*)Allocate_14077A1D0((unsigned long long)pConfig->nIds * 4);
        if (!pIds)
            return false;
        memcpy(pIds, pConfig->pIds, (unsigned long long)pConfig->nIds * 4);
    }
    g_0000000141CFAF00.nIds = pConfig->nIds;
    g_0000000141CFAF00.n00 = pConfig->n7C;
    g_0000000141CFAF00.n10 = pConfig->n80;
    g_0000000141CFAF00.pIds = pIds;
    Ref_14077A1D0 tMade;
    if (pConfig->pfMake)
        tMade = pConfig->pfMake();
    sub_000000014077F310(tMade);
    return g_0000000141D3BC28 != nullptr;
}
