#include <intrin.h>

// Lets go of every shared object that a block keeps in the table behind its slots, then frees the block.
struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
};
struct SharedRef_00000001405A5060;
// noalias (non-original): link-time code generation knew that it keeps no pointer to the reference
__declspec(noalias) void sub_00000001405AD780(SharedRef_00000001405A5060*, Shared_00000001405A5060*);   // 0x00000001405AD780
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10

typedef void (*FreeHook_F5BEE0)(void*, int);
extern FreeHook_F5BEE0 g_0000000141CF8068;  // 0x0000000141CF8068

static inline void Free_F5BEE0(void* p)
{
    FreeHook_F5BEE0 pfn = g_0000000141CF8068;
    if (pfn)
        pfn(p, 0);
    else
        sub_0000000140771F10(p, 0);
}

struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00

    explicit SharedRef_00000001405A5060(Shared_00000001405A5060* p) : pShared(p) {}
    ~SharedRef_00000001405A5060()
    {
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            Shared_00000001405A5060* pOld = pShared;
            pOld->Destroy(0);
            Free_F5BEE0(pOld);
        }
    }
};

struct Header_F5BEE0
{
    unsigned int nBlocks;                   // 0x00
    unsigned int nCount;                    // 0x04

    void sub_0000000140ED7BB0();
};

// 0x0000000140ED7BB0
void Header_F5BEE0::sub_0000000140ED7BB0()
{
    Shared_00000001405A5060** ppEntries = (Shared_00000001405A5060**)((char*)this + ((unsigned long long)nBlocks + 1) * 16);
    for (unsigned int i = 0; i < nCount; ++i)
    {
        Shared_00000001405A5060* pOld = ppEntries[i];
        ppEntries[i] = nullptr;
        SharedRef_00000001405A5060 tRef(pOld);
        sub_00000001405AD780(&tRef, nullptr);
    }
    Free_F5BEE0(this);
}
