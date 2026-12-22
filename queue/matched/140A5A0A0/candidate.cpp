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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_140A565B0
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

    Element_140A565B0() : n18(0), n20(0) {}
};
Element_140A565B0* sub_0000000140A5BF00(Element_140A565B0* pFirst, Element_140A565B0* pLast, Element_140A565B0* pTo);   // 0x0000000140A5BF00
void sub_0000000140A565B0(Element_140A565B0* pFirst, Element_140A565B0* pLast);   // 0x0000000140A565B0

struct Vector_140A5A0A0
{
    Element_140A565B0* pData;                         // 0x00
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
            Element_140A565B0* pNew = (Element_140A565B0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Element_140A565B0), 0x10);
            sub_0000000140A5BF00(pData, pData + nSize, pNew);
            sub_0000000140A565B0(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Element_140A565B0& EmplaceBack();
};

// Appends an empty element and returns it.
// 0x0000000140A5A0A0
Element_140A565B0& Vector_140A5A0A0::EmplaceBack()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Element_140A565B0* pTo = pData + nSize;
    new (pTo) Element_140A565B0();
    ++nSize;
    return *pTo;
}
