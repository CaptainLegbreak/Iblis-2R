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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern const char g_000000014174F058[];   // 0x000000014174F058

struct Message_0000000140743560
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nField18;            // 0x18
    unsigned long long nField20;            // 0x20
    unsigned long long nField28;            // 0x28

    Message_0000000140743560()
        : pVtbl(g_000000014174F058), pMetadata(nullptr)
    {
        nCachedSize = 0;
        nField18 = 0;
        nField20 = 0;
        nField28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    Message_0000000140743560(const Message_0000000140743560& tFrom)
        : Message_0000000140743560()
    {
        MergeFrom(tFrom);
    }
    void MergeFrom(const Message_0000000140743560& from);   // 0x0000000140743560
};

struct Message_1404E97A0;
void sub_00000001404E97A0(Message_1404E97A0* pFirst, Message_1404E97A0* pLast);   // 0x00000001404E97A0

struct Element_1404E9500
{
    Message_0000000140743560 tMessage;                         // 0x00
    int nValue;                             // 0x30
};

struct Array_1404E9500
{
    Element_1404E9500* pData;                     // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static void Destroy(Element_1404E9500* pFirst, Element_1404E9500* pLast)
    {
        sub_00000001404E97A0(reinterpret_cast<Message_1404E97A0*>(pFirst), reinterpret_cast<Message_1404E97A0*>(pLast));
    }

    void EraseTail(Element_1404E9500* pFirst, Element_1404E9500* pLast)
    {
        if (pFirst != pLast)
        {
            Element_1404E9500* pEnd = pData + nSize;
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
            Element_1404E9500* pNew = static_cast<Element_1404E9500*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Element_1404E9500), 16));
            Element_1404E9500* pTo = pNew;
            for (Element_1404E9500 *pFrom = pData, *pEnd = pFrom + nSize; pFrom != pEnd; ++pFrom, ++pTo)
                new (pTo) Element_1404E9500(*pFrom);
            Destroy(pData, pData + nSize);
            if (!bNotOwned)
            {
                Element_1404E9500* pOld = pData;
                sub_0000000140BB4BD0()->Free(pOld);
            }
            bNotOwned = 0;
            pData = pNew;
        }
    }

    void Resize(unsigned long long nNewSize);
};

// 0x00000001404E9500
void Array_1404E9500::Resize(unsigned long long nNewSize)
{
    if (nNewSize < nSize)
    {
        EraseTail(pData + nNewSize, pData + nSize);
    }
    else if (nNewSize > nSize)
    {
        Reserve(nNewSize);
        for (Element_1404E9500 *pElement = pData + nSize, *pEnd = pData + nNewSize; pElement != pEnd; ++pElement)
            new (pElement) Element_1404E9500();
        nSize = nNewSize;
    }
}
