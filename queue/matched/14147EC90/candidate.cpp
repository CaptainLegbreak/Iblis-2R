// iblis: std:c++17
// Grows a vector of wide strings to hold at least nCount: new capacity
// max(nCount, capacity * 3 / 2), entries moved into a block from the process allocator, the old ones destroyed and
// their block freed when the vector owned it.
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

struct Array_A2CEF0;
void sub_00000001409B9FE0(Array_A2CEF0* pString, const wchar_t* pText, unsigned long long nLength);   // 0x00000001409B9FE0

// A wide string with 16 characters of room in itself; the capacity's top bit marks that room.
struct Entry_14147EC90
{
    wchar_t* pData;                             // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10
    wchar_t aBuffer[16];                        // 0x18

    Entry_14147EC90(Entry_14147EC90&& other)
    {
        wchar_t* pOther = other.pData;
        if (other.nCapacity >= 0)
        {
            nCapacity &= 0x7FFFFFFFFFFFFFFFll;
            pData = pOther;
            nSize = other.nSize;
            nCapacity = other.nCapacity & 0x7FFFFFFFFFFFFFFFll;
            other.pData = other.aBuffer;
            other.nSize = 0;
            other.nCapacity = 0x800000000000000Full;
            other.pData[0] = 0;
        }
        else
            sub_00000001409B9FE0(reinterpret_cast<Array_A2CEF0*>(this), pOther, other.nSize);
    }
    ~Entry_14147EC90()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Vector_14147EC90
{
    Entry_14147EC90* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;          //      set: pData is storage the vector does not own

    void Reserve(unsigned long long nCount);
};

// 0x000000014147EC90
void Vector_14147EC90::Reserve(unsigned long long nCount)
{
    if (nCount > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nCount)
            nNew = nCount;
        nCapacity = nNew;
        Entry_14147EC90* pNew = (Entry_14147EC90*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_14147EC90), 0x10);
        Entry_14147EC90* pOut = pNew;
        Entry_14147EC90* pEnd = pData + nSize;
        for (Entry_14147EC90* p = pData; p != pEnd; ++pOut, ++p)
            new (pOut) Entry_14147EC90(std::move(*p));
        pEnd = pData + nSize;
        for (Entry_14147EC90* p = pData; p != pEnd; ++p)
            p->~Entry_14147EC90();
        if (!bFixed)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bFixed = 0;
    }
}
