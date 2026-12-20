#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1404D4C60
{
    char aData[0x58];

    String_1404D4C60(String_1404D4C60&& other);   // 0x00000001404D4C60
};

struct Entry_1404DF9F0
{
    int n00;                                    // 0x00
    int n04;                                    // 0x04
    String_1404D4C60 tName;                     // 0x08
    unsigned long long n60;                     // 0x60
    int n68;                                    // 0x68
    unsigned long long n70;                     // 0x70

    Entry_1404DF9F0(Entry_1404DF9F0&& other)
        : n00(other.n00), n04(other.n04), tName(static_cast<String_1404D4C60&&>(other.tName)), n60(other.n60),
          n68(other.n68), n70(other.n70)
    {
    }
};

// fixed_vector: storage not owned while bit 63 of the capacity is set.
struct Vector_1404DF9F0
{
    Entry_1404DF9F0* pData;                     // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void MoveFrom(Vector_1404DF9F0& other);
};

// Moves other's entries into this already set-up vector: takes over owned storage, otherwise moves the entries,
// into this vector's own buffer when they fit there, or into a new block.
// 0x00000001404DF9F0
void Vector_1404DF9F0::MoveFrom(Vector_1404DF9F0& other)
{
    if (!other.bNotOwned)
    {
        bNotOwned = 0;
        pData = other.pData;
        nSize = other.nSize;
        nCapacity = other.nCapacity;
        other.pData = 0;
        other.nSize = 0;
        other.nCapacity = 0;
        return;
    }
    nSize = 0;
    Entry_1404DF9F0* pFirst = other.pData;
    Entry_1404DF9F0* pLast = pFirst + other.nSize;
    unsigned long long nCount = pLast - pFirst;
    if (nCount > nCapacity || !bNotOwned)
    {
        pData = (Entry_1404DF9F0*)sub_0000000140BB4BD0()->Allocate(nCount * sizeof(Entry_1404DF9F0), 8);
        nCapacity = nCount;
        bNotOwned = 0;
    }
    Entry_1404DF9F0* pDest = pData;
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) Entry_1404DF9F0(static_cast<Entry_1404DF9F0&&>(*pFirst));
    nSize = nCount;
}
