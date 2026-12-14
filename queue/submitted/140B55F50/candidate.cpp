extern "C" void* memcpy(void* pDst, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct sub_0000000140BC7BB0_Allocator;
struct sub_0000000140BC7BB0_Object
{
    sub_0000000140BC7BB0_Allocator* pAllocator;      // +0x00
    char _unk0x08[0x70];
    void* pMemory;                                   // +0x78
    char _unk0x80[0x4];
    int nCount;                                      // +0x84
    char _unk0x88[0xC];
    int nState;                                      // +0x94
};

struct Entry_140B55F50
{
    struct Owner_140B55F50* pOwner;         // 0x00
    int nType;                              // 0x08
    unsigned int nSize;                     // 0x0C
    void* pContext;                         // 0x10
    void* pData;                            // 0x18
};

struct Owner_140B55F50
{
    char unk0x00[0x30];
    sub_0000000140BC7BB0_Object tEntryPool; // 0x30
    char unk0xC8[0xF0 - 0xC8];
    char* pShared;                          // 0xF0
    char unk0xF8[0x178 - 0xF8];
    int nEntries;                           // 0x178
};

void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object* pPool);   // 0x0000000140BC8000
void* sub_0000000140B32460(void* pArena, unsigned int nSize);   // 0x0000000140B32460

// Allocates an entry, copies the payload into the shared arena and counts it.
// 0x0000000140B55F50
Entry_140B55F50* sub_0000000140B55F50(Owner_140B55F50* pOwner, int nType, unsigned int nSize, void* pContext, const void* pSrc)
{
    Entry_140B55F50* pEntry = (Entry_140B55F50*)sub_0000000140BC8000(&pOwner->tEntryPool);
    pEntry->pOwner = pOwner;
    pEntry->nType = nType;
    pEntry->nSize = nSize;
    pEntry->pContext = pContext;
    pEntry->pData = sub_0000000140B32460(pOwner->pShared + 0x890, nSize);
    memcpy(pEntry->pData, pSrc, nSize);
    ++pOwner->nEntries;
    return pEntry;
}
