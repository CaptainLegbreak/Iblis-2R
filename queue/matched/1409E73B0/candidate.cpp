#include <atomic>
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

struct Element_1409E38C0
{
    struct Array
    {
        void* pData;                        // 0x00
        unsigned long long nSize;           // 0x08
        unsigned long long nCapacity : 63;  // 0x10
        unsigned long long bNotOwned : 1;

        Array()
        {
            nSize = 0;
            pData = nullptr;
            nCapacity = 0;
            bNotOwned = 0;
        }
    };
    Array t00;                              // 0x00
    unsigned long long n18;                 // 0x18
    unsigned long long n20;                 // 0x20

    Element_1409E38C0() : n18(0), n20(0) {}
};
Element_1409E38C0* sub_00000001409E9210(Element_1409E38C0* pFirst, Element_1409E38C0* pLast, Element_1409E38C0* pTo);   // 0x00000001409E9210
void sub_00000001409E38C0(Element_1409E38C0* pFirst, Element_1409E38C0* pLast);   // 0x00000001409E38C0

struct Vector_1409E73B0
{
    Element_1409E38C0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Element_1409E38C0* pNew = (Element_1409E38C0*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Element_1409E38C0), 0x10);
            sub_00000001409E9210(pData, pData + nSize, pNew);
            sub_00000001409E38C0(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Element_1409E38C0& EmplaceBack();
};

// Appends an empty element and returns it.
// 0x00000001409E73B0
Element_1409E38C0& Vector_1409E73B0::EmplaceBack()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Element_1409E38C0* pTo = pData + nSize;
    new (pTo) Element_1409E38C0();
    ++nSize;
    return *pTo;
}
