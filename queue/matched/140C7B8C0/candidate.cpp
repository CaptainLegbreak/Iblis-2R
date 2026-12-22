// iblis: std:c++17
// Copies a range of a chained hash table's nodes (a string-view key and a 64-bit value) to the end of a vector of
// 0x30-byte entries, each owning its own copy of the name; returns the back inserter.
#include <new>
#include <utility>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct StringView_140C7B8C0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct String_000000014005D060
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    explicit String_000000014005D060(const StringView_140C7B8C0& tText)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), tText.pData, tText.nSize);
    }
    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
    ~String_000000014005D060()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Pair_140C7B8C0
{
    StringView_140C7B8C0 tKey;              // 0x00
    char p10[0x18];
    unsigned long long nValue;              // 0x28
};
struct Node_140C7B8C0
{
    Node_140C7B8C0* pNext;                  // 0x00
    Pair_140C7B8C0 tValue;                  // 0x08
};

struct Entry_140C7BA80
{
    String_000000014005D060 tName;              // 0x00
    unsigned long long nValue;                  // 0x28

    Entry_140C7BA80(const Pair_140C7B8C0& tNode) : tName(tNode.tKey), nValue(tNode.nValue) {}
    Entry_140C7BA80(Entry_140C7BA80&& other) : tName(std::move(other.tName)), nValue(other.nValue) {}
};

struct Vector_140C7BA80
{
    Entry_140C7BA80* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;          //      set: pData is storage the vector does not own

    void Reserve(unsigned long long nCount);   // 0x0000000140C7BA80

    void PushBack(Entry_140C7BA80&& tEntry)
    {
        const unsigned long long nIndex = &tEntry - pData;   // the entry may be one of ours and move with the block
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Entry_140C7BA80* pOut = pData + nSize;
        if (nIndex < nSize)
            new (pOut) Entry_140C7BA80(std::move(pData[nIndex]));
        else
            new (pOut) Entry_140C7BA80(std::move(tEntry));
        ++nSize;
    }
};

struct Iterator_140C7B8C0
{
    Node_140C7B8C0* pNode;                  // 0x00
    Node_140C7B8C0** ppBucket;              // 0x08
    Node_140C7B8C0** ppEnd;                 // 0x10

    const Pair_140C7B8C0& operator*() const { return pNode->tValue; }
    bool operator!=(const Iterator_140C7B8C0& tOther) const { return pNode != tOther.pNode; }
    Iterator_140C7B8C0& operator++()
    {
        if (pNode)
        {
            pNode = pNode->pNext;
            if (pNode)
                return *this;
        }
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
        return *this;
    }
};

struct Inserter_140C7B8C0
{
    Vector_140C7BA80* pVector;

    Inserter_140C7B8C0(Vector_140C7BA80* p) : pVector(p) {}

    Inserter_140C7B8C0& operator*() { return *this; }
    Inserter_140C7B8C0& operator++() { return *this; }
    Inserter_140C7B8C0& operator=(Entry_140C7BA80&& tEntry)
    {
        pVector->PushBack(std::move(tEntry));
        return *this;
    }
};

// 0x0000000140C7B8C0
Inserter_140C7B8C0 sub_0000000140C7B8C0(Iterator_140C7B8C0 tFirst, Iterator_140C7B8C0 tLast, Inserter_140C7B8C0 tOut)
{
    for (; tFirst != tLast; ++tFirst, ++tOut)
        *tOut = Entry_140C7BA80(*tFirst);
    return tOut;
}
