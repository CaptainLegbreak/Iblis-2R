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

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct KeyList_140BBF620
{
    unsigned long long* pData;      // 0x00
    unsigned long long nCount;      // 0x08
    unsigned long long nCapacity;   // 0x10  top bit is a flag
};

struct InlineKeyList_140BA7E90 : KeyList_140BBF620
{
    unsigned long long aInline[0x40];

    InlineKeyList_140BA7E90()
    {
        pData = aInline;
        nCount = 0;
        nCapacity = 0x8000000000000040ull;
    }
    ~InlineKeyList_140BA7E90()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            sub_0000000140B3AC60()->Free(pData);
            pData = 0;
        }
    }
};

struct Level_140BA7E90
{
    virtual void Slot0();
    virtual int GetLevel();
};

struct LevelHolder_140BA7E90
{
    unsigned long long nTagged;

    Level_140BA7E90* Get()
    {
        if (*(unsigned char*)&nTagged & 1)
            return (Level_140BA7E90*)(nTagged & ~1ull);
        return (Level_140BA7E90*)this;
    }
};

struct Object_140BA7E90
{
    char aUnknown000[0x58];
    LevelHolder_140BA7E90 tLevel;   // 0x58
};

struct State_140BA7E90
{
    char aUnknown000[0x20];
    unsigned long long nKey;        // 0x20
};

struct Entry_140BA7E90
{
    char aUnknown000[0x28];
    int nType;                      // 0x28
    unsigned long long nValue1;     // 0x30
    unsigned long long nValue2;     // 0x38
};

struct Result_140BA7E90
{
    int nType;                      // 0x00
    unsigned long long nValue1;     // 0x08
    unsigned long long nValue2;     // 0x10
};

struct EntryNode_140BA7E90
{
    EntryNode_140BA7E90* pNext;     // 0x00
    unsigned long long nKey;        // 0x08
    Entry_140BA7E90* pEntry;        // 0x10
};

struct NetworkStateManager_140BA7030
{
    char aUnknown000[0xEED8];
    unsigned long long nBuckets;            // 0xEED8
    EntryNode_140BA7E90** ppBuckets;        // 0xEEE0
};

void* sub_0000000140BA7030(NetworkStateManager_140BA7030* pThis, int nState);   // 0x0000000140BA7030
void* sub_0000000140BBF590(unsigned long long nKey);   // 0x0000000140BBF590
void sub_0000000140BBF620(unsigned long long nKey, KeyList_140BBF620* pList);   // 0x0000000140BBF620

extern unsigned long long* g_0000000141C2FDD0;   // 0x0000000141C2FDD0
extern unsigned long long g_0000000141C2FDD8;   // 0x0000000141C2FDD8

// 0x0000000140BA7E90
int sub_0000000140BA7E90(NetworkStateManager_140BA7030* pThis, int nState, Result_140BA7E90* pResult)
{
    pResult->nType = 0;
    pResult->nValue1 = 0;
    pResult->nValue2 = 0;

    State_140BA7E90* pState = (State_140BA7E90*)sub_0000000140BA7030(pThis, nState);
    if (!pState)
        return 0;

    int nBest = 0;
    unsigned long long nBestKey = ~0ull;
    unsigned long long nKey = pState->nKey;
    unsigned long long* pEnd = g_0000000141C2FDD0 + g_0000000141C2FDD8;
    if (std::find(g_0000000141C2FDD0, pEnd, nKey) != pEnd)
    {
        {
            InlineKeyList_140BA7E90 tList;
            sub_0000000140BBF620(nKey, &tList);
            for (int i = 0; i < tList.nCount; ++i)
            {
                int nLevel = 0;
                Object_140BA7E90* pObject = (Object_140BA7E90*)sub_0000000140BBF590(tList.pData[i]);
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
            EntryNode_140BA7E90** ppLink = &pThis->ppBuckets[nHash & (pThis->nBuckets - 1)];
            for (EntryNode_140BA7E90* pNode = *ppLink; pNode; pNode = pNode->pNext)
            {
                if (nBestKey == pNode->nKey)
                    break;
                ppLink = &pNode->pNext;
            }
            if (*ppLink)
            {
                Entry_140BA7E90* pEntry = (*ppLink)->pEntry;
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
