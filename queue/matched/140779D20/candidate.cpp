// iblis: std:c++17
#include <atomic>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// A counted object. The count is a std::atomic<int>: the original changes it with lock inc [p+8] and lock xadd [p+8].
struct Shared_14077A100
{
    virtual void Destroy(int nFlags);
    long nRefs;                             // 0x08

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
struct Module_1407799C0;
bool sub_00000001407799C0(Module_1407799C0* pModule);   // 0x00000001407799C0

// A pack of modules.
struct Pack_140779D20 : Shared_14077A100
{
    char a10[8];                            // 0x10
    Module_1407799C0** ppModules;           // 0x18
    unsigned int nModules;                  // 0x20

    __forceinline bool IsEmpty() const { return nModules == 0; }
    __forceinline void CloseLast()
    {
        Module_1407799C0* const pModule = ppModules[nModules - 1];
        --nModules;
        sub_00000001407799C0(pModule);
    }
};
struct Ref_14077A100
{
    Pack_140779D20* pShared;                // 0x00

    __forceinline Ref_14077A100(const Ref_14077A100& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Ref_14077A100()
    {
        if (pShared)
            pShared->Release();
    }
};
struct RefArray_14077A100
{
    Ref_14077A100* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
};
void sub_000000014077A100(RefArray_14077A100* pArray, unsigned int nIndex);   // 0x000000014077A100

struct ModuleList_1407799C0
{
    RefArray_14077A100 tPacks;              // 0x00
    Module_1407799C0** ppItems;             // 0x10
    unsigned int nCount;                    // 0x18
};
extern ModuleList_1407799C0* g_0000000141CF8E28;   // 0x0000000141CF8E28

// Closes the last module of a pack.
static __forceinline void CloseLast(Pack_140779D20* pPack)
{
    const unsigned int nLast = pPack->nModules - 1;
    Module_1407799C0* const pModule = pPack->ppModules[nLast];
    pPack->nModules = nLast;
    sub_00000001407799C0(pModule);
}

// Takes a pack out of the list and closes its modules, last first. False when it isn't in the list.
// 0x0000000140779D20
bool sub_0000000140779D20(Ref_14077A100 tPack)
{
    for (unsigned int i = 0; i < g_0000000141CF8E28->tPacks.nCount; ++i)
    {
        const Ref_14077A100 t = g_0000000141CF8E28->tPacks.pData[i];
        if (t.pShared == tPack.pShared)
        {
            sub_000000014077A100(&g_0000000141CF8E28->tPacks, i);
            while (tPack.pShared->nModules != 0)
                CloseLast(tPack.pShared);
            return true;
        }
    }
    return false;
}
