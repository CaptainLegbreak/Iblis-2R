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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Record_1402C8100
{
    char aData[0x770];

    Record_1402C8100(const Record_1402C8100& tOther);   // 0x00000001402C8100
};

struct Object_140087380
{
    char aData[0x770];

    ~Object_140087380();   // 0x0000000140087380
};

struct Vector_1402C6F30
{
    Record_1402C8100* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;          //      set: pData is storage the vector does not own

    void Reserve(unsigned long long nCount);
};

// 0x00000001402C6F30
void Vector_1402C6F30::Reserve(unsigned long long nCount)
{
    if (nCount > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nCount)
            nNew = nCount;
        nCapacity = nNew;
        Record_1402C8100* pNew = (Record_1402C8100*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Record_1402C8100), 0x10);
        Record_1402C8100* pOut = pNew;
        Record_1402C8100* pEnd = pData + nSize;
        for (Record_1402C8100* p = pData; p != pEnd; ++pOut, ++p)
            new (pOut) Record_1402C8100(*p);
        pEnd = pData + nSize;
        for (Record_1402C8100* p = pData; p != pEnd; ++p)
            reinterpret_cast<Object_140087380*>(p)->~Object_140087380();
        if (!bFixed)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bFixed = 0;
    }
}
