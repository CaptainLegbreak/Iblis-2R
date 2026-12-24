// iblis: std:c++17
#include <new>
#include <string.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with room for 255 characters in itself.
struct Text_140C21E60
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x100];                    // 0x18

    __forceinline Text_140C21E60()
    {
        nSize = 0;
        pData = aBuffer;
        char* const p = pData;
        *p = 0;
        nCapacity = 0xFF;
        bLocal = 1;
    }
};

struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

struct U64HashTable_1400F9220;
void sub_00000001400F9220(U64HashTable_1400F9220* pMap, unsigned long long nRequested);   // 0x00000001400F9220

struct Node_140C21E60
{
    Node_140C21E60* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Text_140C21E60 tValue;   // 0x10
};

inline unsigned long long Hash_140C21E60(unsigned long long n)
{
    n ^= n >> 33;
    n *= 0xff51afd7ed558ccdull;
    n ^= n >> 33;
    n *= 0xc4ceb9fe1a85ec53ull;
    n ^= n >> 33;
    return n;
}

// A chained hash map with 64-bit keys.
struct Map_140C21E60
{
    unsigned long long nBuckets;            // 0x00
    Node_140C21E60** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Text_140C21E60* Get(const unsigned long long nKey)
    {
        if (!ppBuckets)
            sub_00000001400F9220((U64HashTable_1400F9220*)this, nBuckets);
        Node_140C21E60** ppSlot = &ppBuckets[Hash_140C21E60(nKey) & (nBuckets - 1)];
        Node_140C21E60** ppLink = ppSlot;
        for (Node_140C21E60* p = *ppLink; p && nKey != p->nKey; p = p->pNext)
            ppLink = &p->pNext;
        Node_140C21E60* pNode = *ppLink;
        if (!pNode)
        {
            pNode = (Node_140C21E60*)sub_0000000140BB4BD0()->Allocate(sizeof(Node_140C21E60), 16);
            pNode->pNext = *ppSlot;
            pNode->nKey = nKey;
            new (&pNode->tValue) Text_140C21E60();
            *ppSlot = pNode;
            ++nSize;
            if ((float)nSize / (float)nBuckets > fMaxLoad)
                sub_00000001400F9220((U64HashTable_1400F9220*)this, nBuckets * 2);
        }
        return &pNode->tValue;
    }
};

struct InsertResult_140B1B630
{
    void* pNode;
    void* pBucket;
    void* pEnd;
    bool bInserted;
};

struct Set_140B1B630
{
    char unk0x00[0x20];

    InsertResult_140B1B630 sub_0000000140B1B630(const unsigned long long& nKey);   // 0x0000000140B1B630
};

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

// strlen written out: the original counts the characters in a loop.
__forceinline unsigned long long Length_140C21E60(const char* p)
{
    return *p ? strlen(p) : 0;
}

struct NetworkStateManager
{
    char unk0x0000[0xABC8];
    unsigned long long nRequested;          // 0xABC8
    char unk0xABD0[0xAD08 - 0xABD0];
    Set_140B1B630 tLocked;                  // 0xAD08
    Map_140C21E60 tNames;                   // 0xAD28

    void sub_0000000140C21E60(unsigned long long nCharacter, bool bLock, const char* pszName);
};

// Remembers the character to read, warning when an earlier request is still waiting. Also marks it and keeps its name
// when asked.
// 0x0000000140C21E60
void NetworkStateManager::sub_0000000140C21E60(unsigned long long nCharacter, bool bLock, const char* pszName)
{
    const unsigned long long nKey = nCharacter;
    if (nRequested)
        sub_0000000140BD1C10("\"NetworkStateManager\"", 4, "<>", 0,
            "Requesting to read a character before previous request has been processed. %d will be replaced with %d", nRequested, nKey);
    nRequested = nKey;
    if (bLock)
        tLocked.sub_0000000140B1B630(nCharacter);
    if (pszName)
    {
        Text_140C21E60* const pText = tNames.Get(nKey);
        ((String_140035890*)pText)->assign(pszName, Length_140C21E60(pszName));
    }
}
