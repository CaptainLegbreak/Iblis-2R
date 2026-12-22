// iblis: std:c++17
// Move constructor of a vector of 0x8C-byte records: takes the other vector's block when it owns it (leaving the
// other empty, its fixed-storage bit kept); a vector over fixed storage is copied into a new block instead.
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

struct Record_140268EB0
{
    int aData[0x23];                        // 0x8C bytes
};

struct Vector_140268EB0
{
    Record_140268EB0* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;          //      set: pData is storage the vector does not own

    Vector_140268EB0(Vector_140268EB0&& tOther);
};

// 0x0000000140268EB0
Vector_140268EB0::Vector_140268EB0(Vector_140268EB0&& tOther)
{
    pData = nullptr;
    nSize = 0;
    *(unsigned long long*)((char*)this + 0x10) = 0;
    Record_140268EB0* pBegin = tOther.pData;
    if (!tOther.bFixed)
    {
        pData = pBegin;
        nSize = tOther.nSize;
        nCapacity = tOther.nCapacity;
        bFixed = 0;
        *(unsigned long long*)((char*)&tOther + 0x10) &= 0x8000000000000000ull;
        tOther.pData = nullptr;
        tOther.nSize = 0;
    }
    else
    {
        Record_140268EB0* pEnd = pBegin + tOther.nSize;
        long long nCount = pEnd - pBegin;
        Record_140268EB0* pNew = (Record_140268EB0*)sub_0000000140BB4BD0()->Allocate(nCount * sizeof(Record_140268EB0), 0x10);
        pData = pNew;
        *(unsigned long long*)((char*)this + 0x10) = nCount & 0x7FFFFFFFFFFFFFFFull;
        Record_140268EB0* pOut = pNew;
        for (Record_140268EB0* p = pBegin; p != pEnd; ++pOut, ++p)
            new (pOut) Record_140268EB0(*p);
        nSize = nCount;
    }
}
