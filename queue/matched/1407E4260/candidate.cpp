#include <intrin.h>

typedef void (*Free_0000000140614050)(void*,int);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void** ppBlock);   // 0x00000001407E3030

static inline void FreeBlock(void* p)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, 0);
    else
        reinterpret_cast<Free_0000000140614050>(sub_00000001407E3030)(p, 0);
}

struct Shared_1407E4260
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Entry_1407E4260
{
    Shared_1407E4260* pShared;   // 0x00
    unsigned char pad08[0x20];
};

struct Array_1407E4260
{
    Entry_1407E4260* pEntries;   // 0x00
    unsigned int nCount;         // 0x08
};

// Drops every entry's shared reference (the last reference destroys and frees the object), then frees the entries.
// 0x00000001407E4260
void sub_00000001407E4260(Array_1407E4260* self)
{
    if (self->pEntries)
    {
        for (unsigned int i = 0; i < self->nCount; ++i)
        {
            Entry_1407E4260& tEntry = self->pEntries[i];
            Shared_1407E4260* pShared = tEntry.pShared;
            if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
            {
                pShared->Destroy(0);
                FreeBlock(pShared);
            }
        }
        if (self->pEntries)
            FreeBlock(self->pEntries);
        self->pEntries = nullptr;
    }
}
