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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct WideString_140A2CEF0;
void sub_0000000140A2CBF0(WideString_140A2CEF0* pThis, const wchar_t* pText, unsigned long long nLength);   // 0x0000000140A2CBF0

// A wide string with 16 characters of room in itself; the capacity's top bit marks that room.
struct Entry_14150D2D0
{
    wchar_t* pData;                             // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10
    wchar_t aBuffer[16];                        // 0x18

    Entry_14150D2D0(Entry_14150D2D0&& other)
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
            sub_0000000140A2CBF0(reinterpret_cast<WideString_140A2CEF0*>(this), pOther, other.nSize);
    }
    ~Entry_14150D2D0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Vector_14150D2D0
{
    Entry_14150D2D0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;          //      set: pData is storage the vector does not own

    void Reserve(unsigned long long nCount);
};

// 0x000000014150D2D0
void Vector_14150D2D0::Reserve(unsigned long long nCount)
{
    if (nCount > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nCount)
            nNew = nCount;
        nCapacity = nNew;
        Entry_14150D2D0* pNew = (Entry_14150D2D0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_14150D2D0), 0x10);
        Entry_14150D2D0* pOut = pNew;
        Entry_14150D2D0* pEnd = pData + nSize;
        for (Entry_14150D2D0* p = pData; p != pEnd; ++pOut, ++p)
            new (pOut) Entry_14150D2D0(std::move(*p));
        pEnd = pData + nSize;
        for (Entry_14150D2D0* p = pData; p != pEnd; ++p)
            p->~Entry_14150D2D0();
        if (!bFixed)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bFixed = 0;
    }
}
