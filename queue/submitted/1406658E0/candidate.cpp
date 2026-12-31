// iblis: std:c++17
extern "C" void* memmove(void* pDest, const void* pSrc, unsigned long long nSize);

struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Element_1406658E0
{
    float aValues[15];                      // 0x00
};

// Copies a range over elements that exist already and returns the end of the copy.
inline Element_1406658E0* CopyRange(const Element_1406658E0* pFirst, const Element_1406658E0* pLast, Element_1406658E0* pDest)
{
    unsigned long long nBytes = (pLast - pFirst) * sizeof(Element_1406658E0);
    memmove(pDest, pFirst, nBytes);
    return (Element_1406658E0*)((char*)pDest + nBytes);
}

// Copies a range into raw storage.
__forceinline void ConstructRange(const Element_1406658E0* pFirst, const Element_1406658E0* pLast, Element_1406658E0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
}

// A growable array of 60-byte elements; the top bit of the capacity word marks storage it does not own.
struct Array_1406658E0
{
    Element_1406658E0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    union
    {
        long long nCapacityWord;            // 0x10
        struct
        {
            unsigned long long nCapacity : 63;
            unsigned long long bNotOwned : 1;
        };
    };

    Array_1406658E0& operator=(const Array_1406658E0& tOther);
};

// Copy assignment: reuses the storage when it is large enough, and otherwise replaces it with one of the exact size.
// 0x00000001406658E0
Array_1406658E0& Array_1406658E0::operator=(const Array_1406658E0& tOther)
{
    if (this != &tOther)
    {
        if (tOther.nSize <= nSize)
        {
            CopyRange(tOther.pData, tOther.pData + tOther.nSize, pData);
            nSize = tOther.nSize;
        }
        else if (tOther.nSize <= nCapacity)
        {
            Element_1406658E0* pEnd = CopyRange(tOther.pData, tOther.pData + nSize, pData);
            ConstructRange(tOther.pData + nSize, tOther.pData + tOther.nSize, pEnd);
            nSize = tOther.nSize;
        }
        else
        {
            if (!bNotOwned)
            {
                (&g_0000000141998D18)->Free(pData);
                pData = nullptr;
            }
            Element_1406658E0* pNew = (Element_1406658E0*)(&g_0000000141998D18)->Allocate(tOther.nSize * sizeof(Element_1406658E0), 4);
            ConstructRange(tOther.pData, tOther.pData + tOther.nSize, pNew);
            nSize = tOther.nSize;
            nCapacity = tOther.nSize;
            bNotOwned = 0;
            pData = pNew;
        }
    }
    return *this;
}
