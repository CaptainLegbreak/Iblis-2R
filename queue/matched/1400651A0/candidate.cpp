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

extern const char g_000000014165DD98[];   // 0x000000014165DD98

struct Message_00000001406B1D80
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nField18;            // 0x18
    unsigned long long nField20;            // 0x20
    unsigned long long nField28;            // 0x28

    Message_00000001406B1D80()
        : pVtbl(g_000000014165DD98), pMetadata(nullptr)
    {
        nCachedSize = 0;
        nField18 = 0;
        nField20 = 0;
        nField28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    Message_00000001406B1D80(const Message_00000001406B1D80& tFrom)
        : Message_00000001406B1D80()
    {
        MergeFrom(tFrom);
    }
    void MergeFrom(const Message_00000001406B1D80& from);   // 0x00000001406B1D80
};

struct Owned_1406B1570;
void sub_0000000140065EC0(Owned_1406B1570* pFirst, Owned_1406B1570* pLast);   // 0x0000000140065EC0

struct Element_1400651A0
{
    Message_00000001406B1D80 tMessage;                         // 0x00
    int nValue;                             // 0x30
};

struct Array_1400651A0
{
    Element_1400651A0* pData;                     // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static void Destroy(Element_1400651A0* pFirst, Element_1400651A0* pLast)
    {
        sub_0000000140065EC0(reinterpret_cast<Owned_1406B1570*>(pFirst), reinterpret_cast<Owned_1406B1570*>(pLast));
    }

    void EraseTail(Element_1400651A0* pFirst, Element_1400651A0* pLast)
    {
        if (pFirst != pLast)
        {
            Element_1400651A0* pEnd = pData + nSize;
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
            Element_1400651A0* pNew = static_cast<Element_1400651A0*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Element_1400651A0), 16));
            Element_1400651A0* pTo = pNew;
            for (Element_1400651A0 *pFrom = pData, *pEnd = pFrom + nSize; pFrom != pEnd; ++pFrom, ++pTo)
                new (pTo) Element_1400651A0(*pFrom);
            Destroy(pData, pData + nSize);
            if (!bNotOwned)
            {
                Element_1400651A0* pOld = pData;
                sub_0000000140B3AC60()->Free(pOld);
            }
            bNotOwned = 0;
            pData = pNew;
        }
    }

    void Resize(unsigned long long nNewSize);
};

// 0x00000001400651A0
void Array_1400651A0::Resize(unsigned long long nNewSize)
{
    if (nNewSize < nSize)
    {
        EraseTail(pData + nNewSize, pData + nSize);
    }
    else if (nNewSize > nSize)
    {
        Reserve(nNewSize);
        for (Element_1400651A0 *pElement = pData + nSize, *pEnd = pData + nNewSize; pElement != pEnd; ++pElement)
            new (pElement) Element_1400651A0();
        nSize = nNewSize;
    }
}
