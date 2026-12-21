#include <intrin.h>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_1410E25C0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct SmallArray_00000001407F08C0;
void sub_00000001407F08C0(SmallArray_00000001407F08C0* pArray);   // 0x00000001407F08C0

// Tagged storage (pointer | low 4 tag bits) with a small list and its counts.
struct Storage_1410E25C0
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
                Free_1410E25C0(pStorage);
                nTagged = nTag;
            }
            nCount = 0;
        }
        nUsed = 0;
        sub_00000001407F08C0(reinterpret_cast<SmallArray_00000001407F08C0*>(tList));
    }
};

struct Object_1410E25C0
{
    void* p00;                              // 0x00
    void* pBuffer;                          // 0x08
    char a10[0x08];
    Storage_1410E25C0 tStorage;             // 0x18
    char a50[0x08];
    Shared_0000000140614050* pShared;       // 0x58
};

// Drops the shared reference, clears the storage and frees the buffer.
// 0x00000001410E25C0
Object_1410E25C0* sub_00000001410E25C0(Object_1410E25C0* pThis)
{
    Shared_0000000140614050* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        Free_1410E25C0(pShared);
    }
    pThis->tStorage.Clear();
    if (pThis->pBuffer)
    {
        Free_1410E25C0(pThis->pBuffer);
        pThis->pBuffer = 0;
    }
    return pThis;
}
