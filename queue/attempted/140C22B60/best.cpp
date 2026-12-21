#include <algorithm>

// Finds the highest level any key reachable from a network state's key reports, and when that level is 4,
// copies the entry the manager's table holds for the key that reported it.

struct IAllocator_415AEB00
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct KeyList_140C3A650
{
    unsigned long long* pData;      // 0x00
    unsigned long long nCount;      // 0x08
    unsigned long long nCapacity;   // 0x10  top bit is a flag
};

struct InlineKeyList_140C22B60 : KeyList_140C3A650
{
    unsigned long long aInline[0x40];

    InlineKeyList_140C22B60()
    {
        pData = aInline;
        nCount = 0;
        nCapacity = 0x8000000000000040ull;
    }
    ~InlineKeyList_140C22B60()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            sub_0000000140BB4BD0()->Free(pData);
            pData = 0;
        }
    }
};

struct Level_140C22B60
{
    virtual void Slot0();
    virtual int GetLevel();
};

struct LevelHolder_140C22B60
{
    unsigned long long nTagged;

    Level_140C22B60* Get()
    {
        if (*(unsigned char*)&nTagged & 1)
            return (Level_140C22B60*)(nTagged & ~1ull);
        return (Level_140C22B60*)this;
    }
};

struct Object_140C22B60
{
    char aUnknown000[0x58];
    LevelHolder_140C22B60 tLevel;   // 0x58
};

struct State_140C22B60
{
    char aUnknown000[0x20];
    unsigned long long nKey;        // 0x20
};

struct Entry_140C22B60
{
    char aUnknown000[0x28];
    int nType;                      // 0x28
    unsigned long long nValue1;     // 0x30
    unsigned long long nValue2;     // 0x38
};

struct Result_140C22B60
{
    int nType;                      // 0x00
    unsigned long long nValue1;     // 0x08
    unsigned long long nValue2;     // 0x10
};

struct EntryNode_140C22B60
{
    EntryNode_140C22B60* pNext;     // 0x00
    unsigned long long nKey;        // 0x08
    Entry_140C22B60* pEntry;        // 0x10
};

struct NetworkStateManager_140C21D00
{
    char aUnknown000[0xEED8];
    unsigned long long nBuckets;            // 0xEED8
    EntryNode_140C22B60** ppBuckets;        // 0xEEE0
};

void* sub_0000000140C21D00(NetworkStateManager_140C21D00* pThis, int nState);   // 0x0000000140C21D00
void* sub_0000000140C3A5C0(unsigned long long nKey);   // 0x0000000140C3A5C0
void sub_0000000140C3A650(unsigned long long nKey, KeyList_140C3A650* pList);   // 0x0000000140C3A650

extern unsigned long long* g_0000000141D1EFA0;   // 0x0000000141D1EFA0
extern unsigned long long g_0000000141D1EFA8;   // 0x0000000141D1EFA8

// 0x0000000140C22B60
int sub_0000000140C22B60(NetworkStateManager_140C21D00* pThis, int nState, Result_140C22B60* pResult)
{
    pResult->nType = 0;
    pResult->nValue1 = 0;
    pResult->nValue2 = 0;

    State_140C22B60* pState = (State_140C22B60*)sub_0000000140C21D00(pThis, nState);
    if (!pState)
        return 0;

    int nBest = 0;
    unsigned long long nBestKey = ~0ull;
    unsigned long long nKey = pState->nKey;
    unsigned long long* pEnd = g_0000000141D1EFA0 + g_0000000141D1EFA8;
    if (std::find(g_0000000141D1EFA0, pEnd, nKey) != pEnd)
    {
        {
            InlineKeyList_140C22B60 tList;
            sub_0000000140C3A650(nKey, &tList);
            for (int i = 0; i < tList.nCount; ++i)
            {
                int nLevel = 0;
                Object_140C22B60* pObject = (Object_140C22B60*)sub_0000000140C3A5C0(tList.pData[i]);
                if (pObject && pObject->tLevel.Get())
                    nLevel = pObject->tLevel.Get()->GetLevel();
                if (nLevel > nBest)
                    nBestKey = tList.pData[i];
                nBest = nLevel > nBest ? nLevel : nBest;
            }
        }

        if (nBest == 4 && pThis->ppBuckets)
        {
            unsigned long long nHash = nBestKey;
            nHash ^= nHash >> 33;
            nHash *= 0xff51afd7ed558ccdull;
            nHash ^= nHash >> 33;
            nHash *= 0xc4ceb9fe1a85ec53ull;
            nHash ^= nHash >> 33;
            EntryNode_140C22B60** ppLink = &pThis->ppBuckets[nHash & (pThis->nBuckets - 1)];
            for (EntryNode_140C22B60* pNode = *ppLink; pNode; pNode = pNode->pNext)
            {
                if (nBestKey == pNode->nKey)
                    break;
                ppLink = &pNode->pNext;
            }
            if (*ppLink)
            {
                Entry_140C22B60* pEntry = (*ppLink)->pEntry;
                if (pEntry)
                {
                    pResult->nType = pEntry->nType;
                    pResult->nValue1 = pEntry->nValue1;
                    pResult->nValue2 = pEntry->nValue2;
                }
            }
        }
    }
    return nBest;
}
