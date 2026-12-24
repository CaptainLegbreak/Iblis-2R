// iblis: std:c++17
// appends an element by moving it in; it may be one of the vector's own
#include <new>
struct IMemory_1408838E0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1408838E0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Inner_140533B80
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[0x80];                       // 0x18

    Inner_140533B80(Inner_140533B80&& other);   // 0x0000000140488300
    __forceinline ~Inner_140533B80()
    {
        if (!bBorrowed)
        {
            void* const pOld = pText;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Vector_1408838E0
{
    Inner_140533B80* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Inner_140533B80& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void DestroyRange(Inner_140533B80* p, Inner_140533B80* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Inner_140533B80();
    }
    static __forceinline void MoveRange(Inner_140533B80* p, Inner_140533B80* pEnd, Inner_140533B80* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Inner_140533B80(static_cast<Inner_140533B80&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Inner_140533B80* const pNew = static_cast<Inner_140533B80*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Inner_140533B80), 16));
            Inner_140533B80* pTo = pNew;
            for (Inner_140533B80 *p = pData, *pEnd = pData + nSize; p != pEnd; ++pTo, ++p)
                new (pTo) Inner_140533B80(static_cast<Inner_140533B80&&>(*p));
            for (Inner_140533B80 *pEnd = pData + nSize, *p = pData; p != pEnd; ++p)
                p->~Inner_140533B80();
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(Inner_140533B80&& tValue);
};

// 0x00000001408838E0
void Vector_1408838E0::PushBack(Inner_140533B80&& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Inner_140533B80* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Inner_140533B80(static_cast<Inner_140533B80&&>(pData[nIndex]));
    else
        new (pTo) Inner_140533B80(static_cast<Inner_140533B80&&>(tValue));
    ++nSize;
}
