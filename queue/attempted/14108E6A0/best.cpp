// Frees an array of 16-byte entries holding shared references: drops each reference (the last one destroys and
// frees the object), then frees the array through the installed free hook or the default free and clears it.
#include <intrin.h>

typedef void (*Free_000000014108E6A0)(void* pMemory, int nFlags);
extern Free_000000014108E6A0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_000000014108E6A0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

static __forceinline void FreeMemory_000000014108E6A0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Entry_000000014108E6A0
{
    Shared_000000014108E6A0* pShared;   // 0x00
    void* p08;                          // 0x08

    __forceinline void Release()
    {
        Shared_000000014108E6A0* p = pShared;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            FreeMemory_000000014108E6A0(p);
        }
    }
};

struct Array_000000014108E6A0
{
    Entry_000000014108E6A0* pData;      // 0x00
    unsigned int nCount;                // 0x08
};

// 0x000000014108E6A0
void sub_000000014108E6A0(Array_000000014108E6A0* pArray)
{
    if (!pArray->pData)
        return;
    for (unsigned int i = 0; i < pArray->nCount; ++i)
        pArray->pData[i].Release();
    if (pArray->pData)
        FreeMemory_000000014108E6A0(pArray->pData);
    pArray->pData = 0;
}
