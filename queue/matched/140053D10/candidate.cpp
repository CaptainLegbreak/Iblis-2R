// iblis: std:c++17
// Fills the panel-name table (name to id) and registers its destructor to run at exit. It stands for the compiler's
// dynamic initializer of the table.
#include <cstring>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
struct View_140CBC190;
String_140035890* sub_0000000140CBC190(String_140035890* pString, const View_140CBC190* pView);   // 0x0000000140CBC190
unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860
extern "C" int atexit(void (*pfnExit)());

// A string with a 0x27-character buffer of its own.
struct String_140CBBF10
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x28];             // 0x18

    String_140CBBF10(const char* pText);   // 0x0000000140CBBF10
    __forceinline String_140CBBF10(const String_140CBBF10& tOther)
    {
        sub_0000000140CBC190((String_140035890*)this, (const View_140CBC190*)&tOther);
    }
};

struct Element_140C0B2C0
{
    String_140CBBF10 tName;         // 0x00
    int nId;                        // 0x40

    __forceinline Element_140C0B2C0(const char* pText, int n) : tName(pText), nId(n) {}
    __forceinline Element_140C0B2C0(const Element_140C0B2C0& tOther) : tName(tOther.tName), nId(tOther.nId) {}
    ~Element_140C0B2C0();   // 0x0000000140064A00
};

struct BlzHashNode
{
    BlzHashNode* pNext;             // 0x00
    Element_140C0B2C0 tPair;        // 0x08
};

struct BlzHashTable
{
    unsigned long long nBucketCount;   // 0x00
    BlzHashNode** ppBuckets;           // 0x08
    unsigned long long nSize;          // 0x10
    float fMaxLoadFactor;              // 0x18
};
extern char g_0000000141EAB008[];   // 0x0000000141EAB008
// iblis: differs the table itself, as its initializer sees it
void sub_0000000140CBBFC0(BlzHashTable* pUnused, unsigned long long nRequested);   // 0x0000000140CBBFC0
void sub_00000001415D4DF0();   // 0x00000001415D4DF0

inline int Compare(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long nCommon = nRight >= nLeft ? nLeft : nRight;
    if (nCommon)
    {
        int nResult = memcmp(pLeft, pRight, nCommon);
        if (nResult)
            return nResult;
    }
    return (int)nLeft - (int)nRight;
}

__forceinline BlzHashNode** FindLink(BlzHashNode** ppLink, const String_140CBBF10& tName)
{
    BlzHashNode* pNode = *ppLink;
    if (pNode)
    {
        const unsigned long long nLength = tName.nSize;
        const char* pText = tName.pData;
        do
        {
            if (Compare(pText, nLength, pNode->tPair.tName.pData, pNode->tPair.tName.nSize) == 0)
                break;
            ppLink = &pNode->pNext;
            pNode = *ppLink;
        } while (pNode);
    }
    return ppLink;
}

__forceinline void Insert(BlzHashTable* pMap, const Element_140C0B2C0& tPair)
{
    unsigned long long nHash = sub_0000000140064860(tPair.tName.pData, tPair.tName.nSize);
    if (!pMap->ppBuckets)
        sub_0000000140CBBFC0(pMap, pMap->nBucketCount);
    BlzHashNode** ppLink = FindLink(&pMap->ppBuckets[(pMap->nBucketCount - 1) & nHash], tPair.tName);
    if (!*ppLink)
    {
        BlzHashNode* pNode = static_cast<BlzHashNode*>(sub_0000000140BB4BD0()->Allocate(sizeof(BlzHashNode), 16));
        pNode->pNext = nullptr;
        new (&pNode->tPair) Element_140C0B2C0(tPair);
        *ppLink = pNode;
        ++pMap->nSize;
        if ((float)pMap->nSize / (float)pMap->nBucketCount > pMap->fMaxLoadFactor)
            sub_0000000140CBBFC0(pMap, pMap->nBucketCount * 2);
    }
}

// 0x0000000140053D10
void sub_0000000140053D10()
{
    {
        const Element_140C0B2C0 aPairs[2] = { { "LootFilterProfilePanel", 0 }, { "LootFilterRuleDetailsPanel", 1 } };
        (*(BlzHashTable*)g_0000000141EAB008).nBucketCount = 8;
        (*(BlzHashTable*)g_0000000141EAB008).nSize = 0;
        (*(BlzHashTable*)g_0000000141EAB008).ppBuckets = nullptr;
        (*(BlzHashTable*)g_0000000141EAB008).fMaxLoadFactor = 1.0f;
        for (const Element_140C0B2C0* p = aPairs; p != aPairs + 2; ++p)
            Insert((BlzHashTable*)g_0000000141EAB008, *p);
    }
    atexit(sub_00000001415D4DF0);
}
