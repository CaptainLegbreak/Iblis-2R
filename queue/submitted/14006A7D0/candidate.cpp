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

extern const char g_000000014174A968[];   // 0x000000014174A968

struct Message_0000000140721A80
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nField18;            // 0x18
    unsigned long long nField20;            // 0x20
    unsigned long long nField28;            // 0x28

    Message_0000000140721A80()
        : pVtbl(g_000000014174A968), pMetadata(nullptr)
    {
        nCachedSize = 0;
        nField18 = 0;
        nField20 = 0;
        nField28 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
    }
    Message_0000000140721A80(const Message_0000000140721A80& tFrom)
        : Message_0000000140721A80()
    {
        MergeFrom(tFrom);
    }
    void MergeFrom(const Message_0000000140721A80& from);   // 0x0000000140721A80
};

struct Message_14006B6E0;
void sub_000000014006B6E0(Message_14006B6E0* pFirst, Message_14006B6E0* pLast);   // 0x000000014006B6E0

struct Element_14006A7D0
{
    Message_0000000140721A80 tMessage;                         // 0x00
    int nValue;                             // 0x30
};

struct Array_14006A7D0
{
    Element_14006A7D0* pData;                     // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static void Destroy(Element_14006A7D0* pFirst, Element_14006A7D0* pLast)
    {
        sub_000000014006B6E0(reinterpret_cast<Message_14006B6E0*>(pFirst), reinterpret_cast<Message_14006B6E0*>(pLast));
    }

    void EraseTail(Element_14006A7D0* pFirst, Element_14006A7D0* pLast)
    {
        if (pFirst != pLast)
        {
            Element_14006A7D0* pEnd = pData + nSize;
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
            Element_14006A7D0* pNew = static_cast<Element_14006A7D0*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Element_14006A7D0), 16));
            Element_14006A7D0* pTo = pNew;
            for (Element_14006A7D0 *pFrom = pData, *pEnd = pFrom + nSize; pFrom != pEnd; ++pFrom, ++pTo)
                new (pTo) Element_14006A7D0(*pFrom);
            Destroy(pData, pData + nSize);
            if (!bNotOwned)
            {
                Element_14006A7D0* pOld = pData;
                sub_0000000140BB4BD0()->Free(pOld);
            }
            bNotOwned = 0;
            pData = pNew;
        }
    }

    void Resize(unsigned long long nNewSize);
};

// 0x000000014006A7D0
void Array_14006A7D0::Resize(unsigned long long nNewSize)
{
    if (nNewSize < nSize)
    {
        EraseTail(pData + nNewSize, pData + nSize);
    }
    else if (nNewSize > nSize)
    {
        Reserve(nNewSize);
        for (Element_14006A7D0 *pElement = pData + nSize, *pEnd = pData + nNewSize; pElement != pEnd; ++pElement)
            new (pElement) Element_14006A7D0();
        nSize = nNewSize;
    }
}
