// iblis: std:c++17
#include <atomic>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// A counted object. The count is a std::atomic<int>: the original changes it with lock inc [p+8] and lock xadd [p+8].
struct Shared_1407EB220
{
    virtual void Destroy(int nFlags);
    long nRefs;                             // 0x08

    __forceinline void AddRef() { ++*(std::atomic<int>*)&nRefs; }
    __forceinline void Release()
    {
        if ((*(std::atomic<int>*)&nRefs)-- == 1)
        {
            Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(this, 0);
            else
                sub_00000001407E3030(this, 0);
        }
    }
};
struct Module_1407EAAE0;
bool sub_00000001407EAAE0(Module_1407EAAE0* pModule);   // 0x00000001407EAAE0

// A pack of modules.
struct Pack_1407EAE40 : Shared_1407EB220
{
    char a10[8];                            // 0x10
    Module_1407EAAE0** ppModules;           // 0x18
    unsigned int nModules;                  // 0x20

    __forceinline bool IsEmpty() const { return nModules == 0; }
    __forceinline void CloseLast()
    {
        Module_1407EAAE0* const pModule = ppModules[nModules - 1];
        --nModules;
        sub_00000001407EAAE0(pModule);
    }
};
struct Ref_1407EB220
{
    Pack_1407EAE40* pShared;                // 0x00

    __forceinline Ref_1407EB220(const Ref_1407EB220& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Ref_1407EB220()
    {
        if (pShared)
            pShared->Release();
    }
};
struct RefArray_1407EB220
{
    Ref_1407EB220* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
};
void sub_00000001407EB220(RefArray_1407EB220* pArray, unsigned int nIndex);   // 0x00000001407EB220

struct ModuleList_1407EAAE0
{
    RefArray_1407EB220 tPacks;              // 0x00
    Module_1407EAAE0** ppItems;             // 0x10
    unsigned int nCount;                    // 0x18
};
extern ModuleList_1407EAAE0* g_0000000141DE8038;   // 0x0000000141DE8038

// Closes the last module of a pack.
static __forceinline void CloseLast(Pack_1407EAE40* pPack)
{
    const unsigned int nLast = pPack->nModules - 1;
    Module_1407EAAE0* const pModule = pPack->ppModules[nLast];
    pPack->nModules = nLast;
    sub_00000001407EAAE0(pModule);
}

// Takes a pack out of the list and closes its modules, last first. False when it isn't in the list.
// 0x00000001407EAE40
bool sub_00000001407EAE40(Ref_1407EB220 tPack)
{
    for (unsigned int i = 0; i < g_0000000141DE8038->tPacks.nCount; ++i)
    {
        const Ref_1407EB220 t = g_0000000141DE8038->tPacks.pData[i];
        if (t.pShared == tPack.pShared)
        {
            sub_00000001407EB220(&g_0000000141DE8038->tPacks, i);
            while (tPack.pShared->nModules != 0)
                CloseLast(tPack.pShared);
            return true;
        }
    }
    return false;
}
