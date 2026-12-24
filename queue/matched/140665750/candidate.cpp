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

struct Element_140665750
{
    void* pValue00;                         // 0x00
    void* pValue08;                         // 0x08
};

// Copies a range over elements that exist already and returns the end of the copy.
inline Element_140665750* CopyRange(const Element_140665750* pFirst, const Element_140665750* pLast, Element_140665750* pDest)
{
    unsigned long long nBytes = (pLast - pFirst) * sizeof(Element_140665750);
    memmove(pDest, pFirst, nBytes);
    return (Element_140665750*)((char*)pDest + nBytes);
}

// Copies a range into raw storage.
inline void ConstructRange(const Element_140665750* pFirst, const Element_140665750* pLast, Element_140665750* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
}

// A growable array of 16-byte elements; the top bit of the capacity word marks storage it does not own.
struct Array_140665750
{
    Element_140665750* pData;               // 0x00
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

    Array_140665750& operator=(const Array_140665750& tOther);
};

// Copy assignment: reuses the storage when it is large enough, and otherwise replaces it with one of the exact size.
// 0x0000000140665750
Array_140665750& Array_140665750::operator=(const Array_140665750& tOther)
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
            Element_140665750* pEnd = CopyRange(tOther.pData, tOther.pData + nSize, pData);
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
            Element_140665750* pNew = (Element_140665750*)(&g_0000000141998D18)->Allocate(tOther.nSize * sizeof(Element_140665750), 8);
            ConstructRange(tOther.pData, tOther.pData + tOther.nSize, pNew);
            nSize = tOther.nSize;
            nCapacity = tOther.nSize;
            bNotOwned = 0;
            pData = pNew;
        }
    }
    return *this;
}
