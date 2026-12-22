// iblis: std:c++17
// appends an element by moving it in; it may be one of the vector's own
#include <new>
struct IMemory_1408F4D10
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1408F4D10* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Inner_1405A24B0
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[0x80];                       // 0x18

    Inner_1405A24B0(Inner_1405A24B0&& other);   // 0x00000001404D4A20
    __forceinline ~Inner_1405A24B0()
    {
        if (!bBorrowed)
        {
            void* const pOld = pText;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Vector_1408F4D10
{
    Inner_1405A24B0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Inner_1405A24B0& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void DestroyRange(Inner_1405A24B0* p, Inner_1405A24B0* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Inner_1405A24B0();
    }
    static __forceinline void MoveRange(Inner_1405A24B0* p, Inner_1405A24B0* pEnd, Inner_1405A24B0* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Inner_1405A24B0(static_cast<Inner_1405A24B0&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Inner_1405A24B0* const pNew = static_cast<Inner_1405A24B0*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Inner_1405A24B0), 16));
            Inner_1405A24B0* pTo = pNew;
            for (Inner_1405A24B0 *p = pData, *pEnd = pData + nSize; p != pEnd; ++pTo, ++p)
                new (pTo) Inner_1405A24B0(static_cast<Inner_1405A24B0&&>(*p));
            for (Inner_1405A24B0 *pEnd = pData + nSize, *p = pData; p != pEnd; ++p)
                p->~Inner_1405A24B0();
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(Inner_1405A24B0&& tValue);
};

// 0x00000001408F4D10
void Vector_1408F4D10::PushBack(Inner_1405A24B0&& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Inner_1405A24B0* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Inner_1405A24B0(static_cast<Inner_1405A24B0&&>(pData[nIndex]));
    else
        new (pTo) Inner_1405A24B0(static_cast<Inner_1405A24B0&&>(tValue));
    ++nSize;
}
