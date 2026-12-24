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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct StringView_140BFFFA0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct String_000000014005D040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    explicit String_000000014005D040(const StringView_140BFFFA0& tText)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), tText.pData, tText.nSize);
    }
    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
    ~String_000000014005D040()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Pair_140BFFFA0
{
    StringView_140BFFFA0 tKey;              // 0x00
    char p10[0x18];
    unsigned long long nValue;              // 0x28
};
struct Node_140BFFFA0
{
    Node_140BFFFA0* pNext;                  // 0x00
    Pair_140BFFFA0 tValue;                  // 0x08
};

struct Entry_140C00160
{
    String_000000014005D040 tName;              // 0x00
    unsigned long long nValue;                  // 0x28

    Entry_140C00160(const Pair_140BFFFA0& tNode) : tName(tNode.tKey), nValue(tNode.nValue) {}
    Entry_140C00160(Entry_140C00160&& other) : tName(std::move(other.tName)), nValue(other.nValue) {}
};

struct Vector_140C00160
{
    Entry_140C00160* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;          //      set: pData is storage the vector does not own

    void Reserve(unsigned long long nCount);   // 0x0000000140C00160

    void PushBack(Entry_140C00160&& tEntry)
    {
        const unsigned long long nIndex = &tEntry - pData;   // the entry may be one of ours and move with the block
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Entry_140C00160* pOut = pData + nSize;
        if (nIndex < nSize)
            new (pOut) Entry_140C00160(std::move(pData[nIndex]));
        else
            new (pOut) Entry_140C00160(std::move(tEntry));
        ++nSize;
    }
};

struct Iterator_140BFFFA0
{
    Node_140BFFFA0* pNode;                  // 0x00
    Node_140BFFFA0** ppBucket;              // 0x08
    Node_140BFFFA0** ppEnd;                 // 0x10

    const Pair_140BFFFA0& operator*() const { return pNode->tValue; }
    bool operator!=(const Iterator_140BFFFA0& tOther) const { return pNode != tOther.pNode; }
    Iterator_140BFFFA0& operator++()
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

struct Inserter_140BFFFA0
{
    Vector_140C00160* pVector;

    Inserter_140BFFFA0(Vector_140C00160* p) : pVector(p) {}

    Inserter_140BFFFA0& operator*() { return *this; }
    Inserter_140BFFFA0& operator++() { return *this; }
    Inserter_140BFFFA0& operator=(Entry_140C00160&& tEntry)
    {
        pVector->PushBack(std::move(tEntry));
        return *this;
    }
};

// 0x0000000140BFFFA0
Inserter_140BFFFA0 sub_0000000140BFFFA0(Iterator_140BFFFA0 tFirst, Iterator_140BFFFA0 tLast, Inserter_140BFFFA0 tOut)
{
    for (; tFirst != tLast; ++tFirst, ++tOut)
        *tOut = Entry_140C00160(*tFirst);
    return tOut;
}
