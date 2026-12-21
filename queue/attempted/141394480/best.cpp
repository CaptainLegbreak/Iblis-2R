#include <string.h>
#include <algorithm>

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140CA9E50
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
};

// A node of the string-to-string parameter table.
struct Node_141394480
{
    Node_141394480* pNext;          // 0x00
    String_140035890 tKey;          // 0x08
    String_140035890 tValue;        // 0x30
};

unsigned long long sub_0000000140064860(const char* pData, unsigned long long nSize);   // 0x0000000140064860
Node_141394480** sub_0000000140069FB0(unsigned long long nIndex, Node_141394480** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0
// iblis: differs the bucket chain node type depends on the table; this one maps strings to strings

struct Params_141394480
{
    unsigned long long nBucketCount;    // 0x00
    Node_141394480** ppBuckets;         // 0x08

};

static __forceinline Node_141394480* Find(const Params_141394480* pMap, const char* szKey, unsigned long long nLength)
    {
        String_140035890 tKey;
        sub_000000014005CDA0(&tKey, szKey, nLength);
        Node_141394480* pNode;
        char* pData = tKey.pData;
        Node_141394480** ppTable = pMap->ppBuckets;
        if (!ppTable)
            pNode = 0;
        else
        {
            unsigned long long nHash = sub_0000000140064860(pData, tKey.nSize);
            unsigned long long nIndex = (pMap->nBucketCount - 1) & nHash;
            pNode = *sub_0000000140069FB0(nIndex, &ppTable[nIndex], reinterpret_cast<const String_140CA9E50*>(&tKey));
        }
        if (!tKey.bNotOwned)
            sub_0000000140BB4BD0()->Free(pData);
        return pNode;
    }

extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620

struct Context_141329A30
{
    char unk0x000[0xA8];
    unsigned int nFlags;                    // 0xA8

    bool IsOverride() const
    {
        return (nFlags >> 4) & 1;
    }
    char unk0x0AC[0x1A0 - 0x0AC];
    String_140035890 tFilter;               // 0x1A0
};

struct Source_141394480
{
    char _unk000[0x20];
    String_140035890 tGuid;                 // 0x20
    char _unk048[0x128 - 0x48];
    Context_141329A30* pContext;            // 0x128

    const String_140035890& GetFilter() const
    {
        Context_141329A30* pOwner = pContext;
        if (pOwner && pOwner->IsOverride())
        {
            if (g_0000000141EBD620)
                GetCurrentThreadId();
        }
        return pContext->tFilter;
    }
};

static inline int Compare(const String_140035890& tLeft, const String_140035890& tRight)
{
    unsigned long long nCount = tRight.nSize < tLeft.nSize ? tRight.nSize : tLeft.nSize;
    if (nCount)
    {
        int nResult = memcmp(tLeft.pData, tRight.pData, nCount);
        if (nResult)
            return nResult;
    }
    return (int)(tLeft.nSize - tRight.nSize);
}

// Whether the parameters name this source: its guid when they give one, otherwise its filter.
// 0x0000000141394480
bool sub_0000000141394480(Source_141394480* pThis, const Params_141394480* pParams)
{
    Node_141394480* pGuid = Find(pParams, "guid", 4);
    if (pGuid && Compare(pGuid->tValue, pThis->tGuid) == 0)
        return true;

    Node_141394480* pFilter = Find(pParams, "filter", 6);
    if (pFilter)
    {
        if (Compare(pFilter->tValue, pThis->GetFilter()) != 0)
            return true;
    }
    else if (pThis->GetFilter().nSize != 0)
        return true;
    return false;
}
