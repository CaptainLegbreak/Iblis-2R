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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with room for 255 characters in itself.
struct Text_140BA7190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x100];                    // 0x18

    __forceinline Text_140BA7190()
    {
        nSize = 0;
        pData = aBuffer;
        char* const p = pData;
        *p = 0;
        nCapacity = 0xFF;
        bLocal = 1;
    }
};

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct U64HashTable_1400DD330;
void sub_00000001400DD330(U64HashTable_1400DD330* pMap, unsigned long long nRequested);   // 0x00000001400DD330

struct Node_140BA7190
{
    Node_140BA7190* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Text_140BA7190 tValue;   // 0x10
};

inline unsigned long long Hash_140BA7190(unsigned long long n)
{
    n ^= n >> 33;
    n *= 0xff51afd7ed558ccdull;
    n ^= n >> 33;
    n *= 0xc4ceb9fe1a85ec53ull;
    n ^= n >> 33;
    return n;
}

// A chained hash map with 64-bit keys.
struct Map_140BA7190
{
    unsigned long long nBuckets;            // 0x00
    Node_140BA7190** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Text_140BA7190* Get(const unsigned long long nKey)
    {
        if (!ppBuckets)
            sub_00000001400DD330((U64HashTable_1400DD330*)this, nBuckets);
        Node_140BA7190** ppSlot = &ppBuckets[Hash_140BA7190(nKey) & (nBuckets - 1)];
        Node_140BA7190** ppLink = ppSlot;
        for (Node_140BA7190* p = *ppLink; p && nKey != p->nKey; p = p->pNext)
            ppLink = &p->pNext;
        Node_140BA7190* pNode = *ppLink;
        if (!pNode)
        {
            pNode = (Node_140BA7190*)sub_0000000140B3AC60()->Allocate(sizeof(Node_140BA7190), 16);
            pNode->pNext = *ppSlot;
            pNode->nKey = nKey;
            new (&pNode->tValue) Text_140BA7190();
            *ppSlot = pNode;
            ++nSize;
            if ((float)nSize / (float)nBuckets > fMaxLoad)
                sub_00000001400DD330((U64HashTable_1400DD330*)this, nBuckets * 2);
        }
        return &pNode->tValue;
    }
};

struct InsertResult_140AA1760
{
    void* pNode;
    void* pBucket;
    void* pEnd;
    bool bInserted;
};

struct Set_140AA1760
{
    char unk0x00[0x20];

    InsertResult_140AA1760 sub_0000000140AA1760(const unsigned long long& nKey);   // 0x0000000140AA1760
};

void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

// strlen written out: the original counts the characters in a loop.
__forceinline unsigned long long Length_140BA7190(const char* p)
{
    return *p ? strlen(p) : 0;
}

struct NetworkStateManager
{
    char unk0x0000[0xABC8];
    unsigned long long nRequested;          // 0xABC8
    char unk0xABD0[0xAD08 - 0xABD0];
    Set_140AA1760 tLocked;                  // 0xAD08
    Map_140BA7190 tNames;                   // 0xAD28

    void sub_0000000140BA7190(unsigned long long nCharacter, bool bLock, const char* pszName);
};

// Remembers the character to read, warning when an earlier request is still waiting. Also marks it and keeps its name
// when asked.
// 0x0000000140BA7190
void NetworkStateManager::sub_0000000140BA7190(unsigned long long nCharacter, bool bLock, const char* pszName)
{
    const unsigned long long nKey = nCharacter;
    if (nRequested)
        sub_0000000140B57020("\"NetworkStateManager\"", 4, "<>", 0,
            "Requesting to read a character before previous request has been processed. %d will be replaced with %d", nRequested, nKey);
    nRequested = nKey;
    if (bLock)
        tLocked.sub_0000000140AA1760(nCharacter);
    if (pszName)
    {
        Text_140BA7190* const pText = tNames.Get(nKey);
        ((String_1400357E0*)pText)->assign(pszName, Length_140BA7190(pszName));
    }
}
