// iblis: std:c++17
#include <new>
extern "C" int __cdecl memcmp(const void*, const void*, unsigned long long);
#pragma intrinsic(memcmp)
extern "C" void* memcpy(void* pTarget, const void* pSource, unsigned long long nSize);
extern "C" void* memset(void* pTarget, int nValue, unsigned long long nSize);
#pragma intrinsic(memcpy, memset)

struct Allocator_B2FFD0{virtual void Slot0();virtual void*Alloc(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};

struct Key_140B3D650
{
    unsigned long long nLow;                // 0x00
    unsigned long long nHigh;               // 0x08

    bool operator==(const Key_140B3D650& tOther) const { return memcmp(this, &tOther, sizeof(*this)) == 0; }
};

struct Value_140B3D650
{
    unsigned long long aWords[2] = {};      // 0x00
    unsigned long long nCount;              // 0x10

    Value_140B3D650()
    {
        aWords[1] = 0;
        nCount = 0;
    }
};

struct Entry_140B3D650
{
    Key_140B3D650 tKey;                     // 0x00
    Value_140B3D650 tValue;                 // 0x10
};

struct Table_B2FFD0
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140B3D650* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    Allocator_B2FFD0* pAllocator;           // 0x18
    unsigned int nBucketCount;              // 0x20
    unsigned int nCount;                    // 0x24
    unsigned int nEntryCapacity;            // 0x28
};

struct EmplaceResult_140B3D650
{
    Entry_140B3D650* pEntry;                // 0x00
    bool bInserted;                         // 0x08
};

struct Map_140B3D650 : Table_B2FFD0
{
    EmplaceResult_140B3D650 Emplace(const Key_140B3D650& tKey);   // 0x0000000140B3D650
};

// Gives back, takes or resizes memory, as the size says.
typedef void* (*Resize_140B3D330)(void* pContext, void* pOld, unsigned long long nSize, unsigned long long nAlign, bool bFlag, const char* szName, int nLine);

struct Adapter_140B2F0D0
{
    char pad00[8];
    Resize_140B3D330 pfnResize;             // 0x08
    void* pContext;                         // 0x10
};
Adapter_140B2F0D0* sub_0000000140B2F0D0();   // 0x0000000140B2F0D0

inline unsigned char* Allocate_140B3D330(unsigned long long nSize)
{
    if (nSize == 0)
        return nullptr;
    Adapter_140B2F0D0* pAdapter = sub_0000000140B2F0D0();
    return (unsigned char*)pAdapter->pfnResize(pAdapter->pContext, nullptr, nSize, 16, true, "", 0);
}

// A shader's constant block: its bytes, then one changed bit for each of its bytes.
struct Block_140B3D330
{
    unsigned int nSize;                     // 0x00
    unsigned char* pData;                   // 0x08
    unsigned char* pChanged;                // 0x10
};

struct Store_140B3D330
{
    char pad00[8];
    Map_140B3D650 tBlocks;                  // 0x08

    unsigned char Set(const Key_140B3D650& tKey, const void* pData, unsigned int nSize);
};

// Keeps a copy of the block under its key. A block that is there already has to have the same size (9 if it does not).
// 0x0000000140B3D330
unsigned char Store_140B3D330::Set(const Key_140B3D650& tKey, const void* pData, unsigned int nSize)
{
    EmplaceResult_140B3D650 tResult = tBlocks.Emplace(tKey);
    Block_140B3D330* pBlock = (Block_140B3D330*)&tResult.pEntry->tValue;
    if (!tResult.bInserted)
    {
        if (pBlock->nSize != nSize)
            return 9;
        memcpy(pBlock->pData, pData, nSize);
        return 0;
    }
    const unsigned long long nMask = (unsigned long long)(nSize + 7) / 8;
    pBlock->nSize = nSize;
    pBlock->pData = Allocate_140B3D330(nSize + nMask);
    pBlock->pChanged = pBlock->pData ? pBlock->pData + nSize : nullptr;
    memcpy(pBlock->pData, pData, nSize);
    memset(pBlock->pData + nSize, 0xFF, nMask);
    return 0;
}
