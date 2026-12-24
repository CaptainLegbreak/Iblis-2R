#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_14105E2F0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct SmallArray_000000014077F7A0;
void sub_000000014077F7A0(SmallArray_000000014077F7A0* pArray);   // 0x000000014077F7A0

// Tagged storage (pointer | low 4 tag bits) with a small list and its counts.
struct Storage_14105E2F0
{
    unsigned long long nTagged;             // 0x00
    char tList[0x28];                       // 0x08
    int nCount;                             // 0x30
    int nUsed;                              // 0x34

    void Clear()
    {
        if (nCount)
        {
            unsigned long long nTag = nTagged & 0xF;
            void* pStorage = reinterpret_cast<void*>(nTagged - nTag);
            if (pStorage)
            {
                Free_14105E2F0(pStorage);
                nTagged = nTag;
            }
            nCount = 0;
        }
        nUsed = 0;
        sub_000000014077F7A0(reinterpret_cast<SmallArray_000000014077F7A0*>(tList));
    }
};

struct Object_14105E2F0
{
    void* p00;                              // 0x00
    void* pBuffer;                          // 0x08
    char a10[0x08];
    Storage_14105E2F0 tStorage;             // 0x18
    char a50[0x08];
    Shared_00000001405A5060* pShared;       // 0x58
};

// Drops the shared reference, clears the storage and frees the buffer.
// 0x000000014105E2F0
Object_14105E2F0* sub_000000014105E2F0(Object_14105E2F0* pThis)
{
    Shared_00000001405A5060* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        Free_14105E2F0(pShared);
    }
    pThis->tStorage.Clear();
    if (pThis->pBuffer)
    {
        Free_14105E2F0(pThis->pBuffer);
        pThis->pBuffer = 0;
    }
    return pThis;
}
