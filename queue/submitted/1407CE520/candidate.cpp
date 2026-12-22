extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <cstring>

typedef unsigned long long uint64_t;
uint64_t sub_0000000140064860(const void* key, uint64_t len);   // 0x0000000140064860

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Node_1407CE520
{
    Node_1407CE520* pNext;                  // 0x00
    String_140035890 tKey;                  // 0x08
    void* pValue;                           // 0x30
};

static __forceinline int CompareText(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long nCompare = nRight >= nLeft ? nLeft : nRight;
    if (nCompare)
    {
        int nResult = memcmp(pLeft, pRight, nCompare);
        if (nResult)
            return nResult;
    }
    return (int)nLeft == (int)nRight ? 0 : 1;
}

struct Map_1407CE520
{
    unsigned long long nBuckets;            // 0x00
    Node_1407CE520** ppBuckets;             // 0x08

    __forceinline Node_1407CE520* Find(const char* pData, const String_140035890& tKey)
    {
        Node_1407CE520** pp = ppBuckets;
        if (!pp)
            return nullptr;
        unsigned long long nSize = tKey.nSize;
        unsigned long long nHash = sub_0000000140064860(pData, nSize);
        nHash = (nBuckets - 1) & nHash;
        { void* q; if (nHash) q = 0; else q = (void*)nHash; if (q) { _ReadWriteBarrier(); } }
        Node_1407CE520** ppLink = &pp[nHash];
        for (Node_1407CE520* pNode = *ppLink; pNode; pNode = pNode->pNext)
        {
            if (CompareText(pData, nSize, pNode->tKey.pData, pNode->tKey.nSize) == 0)
                break;
            ppLink = &pNode->pNext;
        }
        return *ppLink;
    }
};

struct Owner_1407CDA10;
extern Owner_1407CDA10* g_0000000141EFA888;   // 0x0000000141EFA888
void sub_00000001407CE310();   // 0x00000001407CE310

// Looks a value up by name in the global table, which is made on first use; null when there is none.
// 0x00000001407CE520
void* sub_00000001407CE520(const char* szName)
{
    sub_00000001407CE310();
    Map_1407CE520* pMap = reinterpret_cast<Map_1407CE520*>(g_0000000141EFA888);
    String_140035890 tKey;
    sub_000000014005CDA0(&tKey, szName, *szName ? strlen(szName) : 0);
    char* pData = tKey.pData;
    Node_1407CE520* pNode = pMap->Find(pData, tKey);
    if (!(tKey.nCapacity & 0x8000000000000000ull))
        sub_0000000140BB4BD0()->Free(pData);
    if (!pNode)
        return nullptr;
    return &pNode->pValue;
}
