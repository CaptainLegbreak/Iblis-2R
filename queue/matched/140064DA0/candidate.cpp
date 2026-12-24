// iblis: std:c++17
// Resizes an array of protobuf messages with an int beside each: destroys the tail, or grows (by half again, at
// least to the size) and value-initialises the new elements.
#include <cstring>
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

extern const char g_000000014165D7D0[];   // 0x000000014165D7D0

struct Message_00000001406AFD80
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nField18;            // 0x18
    unsigned long long nField20;            // 0x20
    unsigned long long nField28;            // 0x28

    Message_00000001406AFD80()
        : pVtbl(g_000000014165D7D0), pMetadata(nullptr)
    {
        nCachedSize = 0;
        nField18 = 0;
        nField20 = 0;
        nField28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    Message_00000001406AFD80(const Message_00000001406AFD80& tFrom)
        : Message_00000001406AFD80()
    {
        MergeFrom(tFrom);
    }
    void MergeFrom(const Message_00000001406AFD80& from);   // 0x00000001406AFD80
};

struct Owned_1406AF350;
void sub_0000000140065DC0(Owned_1406AF350* pFirst, Owned_1406AF350* pLast);   // 0x0000000140065DC0

struct Element_140064DA0
{
    Message_00000001406AFD80 tMessage;                         // 0x00
    int nValue;                             // 0x30
};

struct Array_140064DA0
{
    Element_140064DA0* pData;                     // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static void Destroy(Element_140064DA0* pFirst, Element_140064DA0* pLast)
    {
        sub_0000000140065DC0(reinterpret_cast<Owned_1406AF350*>(pFirst), reinterpret_cast<Owned_1406AF350*>(pLast));
    }

    void EraseTail(Element_140064DA0* pFirst, Element_140064DA0* pLast)
    {
        if (pFirst != pLast)
        {
            Element_140064DA0* pEnd = pData + nSize;
            for (; pLast != pEnd; ++pFirst, ++pLast)
                *pFirst = *pLast;
            Destroy(pFirst, pEnd);
            nSize = pFirst - pData;
        }
    }

    void Reserve(unsigned long long nNeeded)
    {
        if (nNeeded > nCapacity)
        {
            unsigned long long nNew = (nCapacity >> 1) + nCapacity;
            if (nNew < nNeeded)
                nNew = nNeeded;
            nCapacity = nNew;
            Element_140064DA0* pNew = static_cast<Element_140064DA0*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Element_140064DA0), 16));
            Element_140064DA0* pTo = pNew;
            for (Element_140064DA0 *pFrom = pData, *pEnd = pFrom + nSize; pFrom != pEnd; ++pFrom, ++pTo)
                new (pTo) Element_140064DA0(*pFrom);
            Destroy(pData, pData + nSize);
            if (!bNotOwned)
            {
                Element_140064DA0* pOld = pData;
                sub_0000000140B3AC60()->Free(pOld);
            }
            bNotOwned = 0;
            pData = pNew;
        }
    }

    void Resize(unsigned long long nNewSize);
};

// 0x0000000140064DA0
void Array_140064DA0::Resize(unsigned long long nNewSize)
{
    if (nNewSize < nSize)
    {
        EraseTail(pData + nNewSize, pData + nSize);
    }
    else if (nNewSize > nSize)
    {
        Reserve(nNewSize);
        for (Element_140064DA0 *pElement = pData + nSize, *pEnd = pData + nNewSize; pElement != pEnd; ++pElement)
            new (pElement) Element_140064DA0();
        nSize = nNewSize;
    }
}
