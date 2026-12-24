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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
struct View_140C40EE0;
String_1400357E0* sub_0000000140C40EE0(String_1400357E0* pString, const View_140C40EE0* pView);   // 0x0000000140C40EE0
unsigned long long sub_000000014005F960(const void* key, unsigned long long len);   // 0x000000014005F960
extern "C" int atexit(void (*pfnExit)());

// A string with a 0x27-character buffer of its own.
struct String_140C40C60
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x28];             // 0x18

    String_140C40C60(const char* pText);   // 0x0000000140C40C60
    __forceinline String_140C40C60(const String_140C40C60& tOther)
    {
        sub_0000000140C40EE0((String_1400357E0*)this, (const View_140C40EE0*)&tOther);
    }
};

struct Element_140B905F0
{
    String_140C40C60 tName;         // 0x00
    int nId;                        // 0x40

    __forceinline Element_140B905F0(const char* pText, int n) : tName(pText), nId(n) {}
    __forceinline Element_140B905F0(const Element_140B905F0& tOther) : tName(tOther.tName), nId(tOther.nId) {}
    ~Element_140B905F0();   // 0x000000014005FB00
};

struct BlzHashNode
{
    BlzHashNode* pNext;             // 0x00
    Element_140B905F0 tPair;        // 0x08
};

struct BlzHashTable
{
    unsigned long long nBucketCount;   // 0x00
    BlzHashNode** ppBuckets;           // 0x08
    unsigned long long nSize;          // 0x10
    float fMaxLoadFactor;              // 0x18
};
extern BlzHashTable g_0000000141DBBC30;   // 0x0000000141DBBC30
void sub_0000000140C40D10(BlzHashTable* pUnused, unsigned long long nRequested);   // 0x0000000140C40D10
void sub_0000000141546630();   // 0x0000000141546630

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

__forceinline BlzHashNode** FindLink(BlzHashNode** ppLink, const String_140C40C60& tName)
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

__forceinline void Insert(BlzHashTable* pMap, const Element_140B905F0& tPair)
{
    unsigned long long nHash = sub_000000014005F960(tPair.tName.pData, tPair.tName.nSize);
    if (!pMap->ppBuckets)
        sub_0000000140C40D10(pMap, pMap->nBucketCount);
    BlzHashNode** ppLink = FindLink(&pMap->ppBuckets[(pMap->nBucketCount - 1) & nHash], tPair.tName);
    if (!*ppLink)
    {
        BlzHashNode* pNode = static_cast<BlzHashNode*>(sub_0000000140B3AC60()->Allocate(sizeof(BlzHashNode), 16));
        pNode->pNext = nullptr;
        new (&pNode->tPair) Element_140B905F0(tPair);
        *ppLink = pNode;
        ++pMap->nSize;
        if ((float)pMap->nSize / (float)pMap->nBucketCount > pMap->fMaxLoadFactor)
            sub_0000000140C40D10(pMap, pMap->nBucketCount * 2);
    }
}

// 0x0000000140053C30
void sub_0000000140053C30()
{
    {
        const Element_140B905F0 aPairs[2] = { { "LootFilterProfilePanel", 0 }, { "LootFilterRuleDetailsPanel", 1 } };
        g_0000000141DBBC30.nBucketCount = 8;
        g_0000000141DBBC30.nSize = 0;
        g_0000000141DBBC30.ppBuckets = nullptr;
        g_0000000141DBBC30.fMaxLoadFactor = 1.0f;
        for (const Element_140B905F0* p = aPairs; p != aPairs + 2; ++p)
            Insert(&g_0000000141DBBC30, *p);
    }
    atexit(sub_0000000141546630);
}
