// iblis: std:c++17
// Grows a vector of 0x770-byte records to hold at least nCount: new capacity max(nCount, capacity * 3 / 2), records
// copy-constructed into a block from the process allocator, the old ones destroyed and their block freed when the
// vector owned it.
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Record_14027ECA0
{
    char aData[0x6F8];

    Record_14027ECA0(const Record_14027ECA0& tOther);   // 0x000000014027ECA0
};

struct Object_140078550
{
    char aData[0x6F8];

    ~Object_140078550();   // 0x0000000140078550
};

struct Vector_14027DB60
{
    Record_14027ECA0* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;          //      set: pData is storage the vector does not own

    void Reserve(unsigned long long nCount);
};

// 0x000000014027DB60
void Vector_14027DB60::Reserve(unsigned long long nCount)
{
    if (nCount > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nCount)
            nNew = nCount;
        nCapacity = nNew;
        Record_14027ECA0* pNew = (Record_14027ECA0*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Record_14027ECA0), 0x10);
        Record_14027ECA0* pOut = pNew;
        Record_14027ECA0* pEnd = pData + nSize;
        for (Record_14027ECA0* p = pData; p != pEnd; ++pOut, ++p)
            new (pOut) Record_14027ECA0(*p);
        pEnd = pData + nSize;
        for (Record_14027ECA0* p = pData; p != pEnd; ++p)
            reinterpret_cast<Object_140078550*>(p)->~Object_140078550();
        if (!bFixed)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bFixed = 0;
    }
}
