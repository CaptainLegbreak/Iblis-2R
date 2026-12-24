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

extern const char g_00000001416B5F58[];   // 0x00000001416B5F58

struct Message_0000000140CE2DC0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nField18;            // 0x18
    unsigned long long nField20;            // 0x20
    unsigned long long nField28;            // 0x28

    Message_0000000140CE2DC0()
        : pVtbl(g_00000001416B5F58), pMetadata(nullptr)
    {
        nCachedSize = 0;
        nField18 = 0;
        nField20 = 0;
        nField28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    Message_0000000140CE2DC0(const Message_0000000140CE2DC0& tFrom)
        : Message_0000000140CE2DC0()
    {
        MergeFrom(tFrom);
    }
    void MergeFrom(const Message_0000000140CE2DC0& from);   // 0x0000000140CE2DC0
};

struct Message_140C19E40;
void sub_0000000140C19E40(Message_140C19E40* pFirst, Message_140C19E40* pLast);   // 0x0000000140C19E40

struct Element_140C18300
{
    Message_0000000140CE2DC0 tMessage;                         // 0x00
    int nValue;                             // 0x30
};

struct Array_140C18300
{
    Element_140C18300* pData;                     // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static void Destroy(Element_140C18300* pFirst, Element_140C18300* pLast)
    {
        sub_0000000140C19E40(reinterpret_cast<Message_140C19E40*>(pFirst), reinterpret_cast<Message_140C19E40*>(pLast));
    }

    void EraseTail(Element_140C18300* pFirst, Element_140C18300* pLast)
    {
        if (pFirst != pLast)
        {
            Element_140C18300* pEnd = pData + nSize;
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
            Element_140C18300* pNew = static_cast<Element_140C18300*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Element_140C18300), 16));
            Element_140C18300* pTo = pNew;
            for (Element_140C18300 *pFrom = pData, *pEnd = pFrom + nSize; pFrom != pEnd; ++pFrom, ++pTo)
                new (pTo) Element_140C18300(*pFrom);
            Destroy(pData, pData + nSize);
            if (!bNotOwned)
            {
                Element_140C18300* pOld = pData;
                sub_0000000140B3AC60()->Free(pOld);
            }
            bNotOwned = 0;
            pData = pNew;
        }
    }

    void Resize(unsigned long long nNewSize);
};

// 0x0000000140C18300
void Array_140C18300::Resize(unsigned long long nNewSize)
{
    if (nNewSize < nSize)
    {
        EraseTail(pData + nNewSize, pData + nSize);
    }
    else if (nNewSize > nSize)
    {
        Reserve(nNewSize);
        for (Element_140C18300 *pElement = pData + nSize, *pEnd = pData + nNewSize; pElement != pEnd; ++pElement)
            new (pElement) Element_140C18300();
        nSize = nNewSize;
    }
}
