// iblis: std:c++17
// iblis: std:c++17
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void FreeText(char* pText)
{
    sub_0000000140B3AC60()->Free(pText);
}

struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_14007A040()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 15;
        bLocal = 1;
        *pData = 0;
    }
    __forceinline ~String_14007A040()
    {
        if (!bLocal)
            FreeText(pData);
    }
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct Range_141311110
{
    int nFirst = 0;                         // 0x00
    short nSecond = 0;                      // 0x04
};

struct Entry_141311110
{
    int nKind;                              // 0x00
    String_14007A040 tText;                 // 0x08
    Range_141311110 tRange;                 // 0x30

    Entry_141311110() = default;
    __forceinline Entry_141311110& operator=(Entry_141311110&& tOther)
    {
        nKind = tOther.nKind;
        tText.MoveFrom(tOther.tText);
        tRange.nFirst = tOther.tRange.nFirst;
        tRange.nSecond = tOther.tRange.nSecond;
        return *this;
    }
    __forceinline Entry_141311110(int nTheKind, int nFirst, short nSecond)
    {
        nKind = nTheKind;
        tRange.nFirst = nFirst;
        tRange.nSecond = nSecond;
    }
};

struct U64HashTable_1400DD330;
void sub_00000001400DD330(U64HashTable_1400DD330* pMap, unsigned long long nRequested);   // 0x00000001400DD330

struct Node_141311110
{
    Node_141311110* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Entry_141311110 tValue;   // 0x10
};

inline unsigned long long Hash_141311110(unsigned long long n)
{
    n ^= n >> 33;
    n *= 0xff51afd7ed558ccdull;
    n ^= n >> 33;
    n *= 0xc4ceb9fe1a85ec53ull;
    n ^= n >> 33;
    return n;
}

// A chained hash map with 64-bit keys.
struct Map_141311110
{
    unsigned long long nBuckets;            // 0x00
    Node_141311110** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Entry_141311110* Get(const unsigned long long& nKey)
    {
        if (!ppBuckets)
            sub_00000001400DD330((U64HashTable_1400DD330*)this, nBuckets);
        Node_141311110** ppSlot = &ppBuckets[Hash_141311110(nKey) & (nBuckets - 1)];
        Node_141311110** ppLink = ppSlot;
        for (Node_141311110* p = *ppLink; p && nKey != p->nKey; p = p->pNext)
            ppLink = &p->pNext;
        Node_141311110* pNode = *ppLink;
        if (!pNode)
        {
            pNode = (Node_141311110*)sub_0000000140B3AC60()->Allocate(sizeof(Node_141311110), 16);
            pNode->pNext = *ppSlot;
            pNode->nKey = nKey;
            new (&pNode->tValue) Entry_141311110();
            *ppSlot = pNode;
            ++nSize;
            if ((float)nSize / (float)nBuckets > fMaxLoad)
                sub_00000001400DD330((U64HashTable_1400DD330*)this, nBuckets * 2);
        }
        return &pNode->tValue;
    }
};

struct Owner_141311110
{
    char unk0x00[0x10];
    unsigned long long nLastId;             // 0x10
    Map_141311110 tEntries;                 // 0x18

    unsigned long long sub_0000000141311110(int nFirst, short nSecond);
};

// Adds an entry of the second kind under a new id. Returns the id.
// 0x0000000141311110
unsigned long long Owner_141311110::sub_0000000141311110(int nFirst, short nSecond)
{
    const unsigned long long nId = nLastId + 1;
    nLastId = nId;
    *tEntries.Get(nId) = Entry_141311110(2, nFirst, nSecond);
    return nId;
}
