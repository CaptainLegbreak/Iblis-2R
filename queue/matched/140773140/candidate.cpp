#include <intrin.h>

typedef void (*Free_00000001405A5060)(void*,int);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void** ppBlock);   // 0x0000000140771F10

static inline void FreeBlock(void* p)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        reinterpret_cast<Free_00000001405A5060>(sub_0000000140771F10)(p, 0);
}

struct Shared_140773140
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Entry_140773140
{
    Shared_140773140* pShared;   // 0x00
    unsigned char pad08[0x20];
};

struct Array_140773140
{
    Entry_140773140* pEntries;   // 0x00
    unsigned int nCount;         // 0x08
};

// Drops every entry's shared reference (the last reference destroys and frees the object), then frees the entries.
// 0x0000000140773140
void sub_0000000140773140(Array_140773140* self)
{
    if (self->pEntries)
    {
        for (unsigned int i = 0; i < self->nCount; ++i)
        {
            Entry_140773140& tEntry = self->pEntries[i];
            Shared_140773140* pShared = tEntry.pShared;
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
