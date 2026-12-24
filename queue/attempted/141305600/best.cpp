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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_140C2E2D0
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
};

// A node of the string-to-string parameter table.
struct Node_141305600
{
    Node_141305600* pNext;          // 0x00
    String_1400357E0 tKey;          // 0x08
    String_1400357E0 tValue;        // 0x30
};

unsigned long long sub_000000014005F960(const char* pData, unsigned long long nSize);   // 0x000000014005F960
Node_141305600** sub_0000000140064A60(unsigned long long nIndex, Node_141305600** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60
// iblis: differs the bucket chain node type depends on the table; this one maps strings to strings

struct Params_141305600
{
    unsigned long long nBucketCount;    // 0x00
    Node_141305600** ppBuckets;         // 0x08

};

static __forceinline Node_141305600* Find(const Params_141305600* pMap, const char* szKey, unsigned long long nLength)
    {
        String_1400357E0 tKey;
        sub_000000014005CDB0(&tKey, szKey, nLength);
        Node_141305600* pNode;
        char* pData = tKey.pData;
        Node_141305600** ppTable = pMap->ppBuckets;
        if (!ppTable)
            pNode = 0;
        else
        {
            unsigned long long nHash = sub_000000014005F960(pData, tKey.nSize);
            unsigned long long nIndex = (pMap->nBucketCount - 1) & nHash;
            pNode = *sub_0000000140064A60(nIndex, &ppTable[nIndex], reinterpret_cast<const String_140C2E2D0*>(&tKey));
        }
        if (!tKey.bNotOwned)
            sub_0000000140B3AC60()->Free(pData);
        return pNode;
    }

extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268

struct Context_1412A3480
{
    char unk0x000[0xA8];
    unsigned int nFlags;                    // 0xA8

    bool IsOverride() const
    {
        return (nFlags >> 4) & 1;
    }
    char unk0x0AC[0x1A0 - 0x0AC];
    String_1400357E0 tFilter;               // 0x1A0
};

struct Source_141305600
{
    char _unk000[0x20];
    String_1400357E0 tGuid;                 // 0x20
    char _unk048[0x128 - 0x48];
    Context_1412A3480* pContext;            // 0x128

    const String_1400357E0& GetFilter() const
    {
        Context_1412A3480* pOwner = pContext;
        if (pOwner && pOwner->IsOverride())
        {
            if (g_0000000141DCE268)
                GetCurrentThreadId();
        }
        return pContext->tFilter;
    }
};

static inline int Compare(const String_1400357E0& tLeft, const String_1400357E0& tRight)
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
// 0x0000000141305600
bool sub_0000000141305600(Source_141305600* pThis, const Params_141305600* pParams)
{
    Node_141305600* pGuid = Find(pParams, "guid", 4);
    if (pGuid && Compare(pGuid->tValue, pThis->tGuid) == 0)
        return true;

    Node_141305600* pFilter = Find(pParams, "filter", 6);
    if (pFilter)
    {
        if (Compare(pFilter->tValue, pThis->GetFilter()) != 0)
            return true;
    }
    else if (pThis->GetFilter().nSize != 0)
        return true;
    return false;
}
