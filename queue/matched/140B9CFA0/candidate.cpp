// Erases [pFirst, pLast) from an array of 0x30-byte keyed entries: moves the tail down (type copied, name
// move-assigned), frees the owned name buffers of the now-unused tail, and recounts. Returns pFirst.

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Key_140B9CFA0
{
    int nType;                                  // 0x00
    String_14007A040 tName;      // 0x08
};

struct KeyArray_140B9CFA0
{
    Key_140B9CFA0* pData;                       // 0x00
    unsigned long long nSize;                   // 0x08

    Key_140B9CFA0* sub_0000000140B9CFA0(Key_140B9CFA0* pFirst, Key_140B9CFA0* pLast);
};

// 0x0000000140B9CFA0
Key_140B9CFA0* KeyArray_140B9CFA0::sub_0000000140B9CFA0(Key_140B9CFA0* pFirst, Key_140B9CFA0* pLast)
{
    if (pFirst == pLast)
        return pLast;

    Key_140B9CFA0* pDest = pFirst;
    for (Key_140B9CFA0* pIt = pLast, *pEnd = pData + nSize; pIt != pEnd; ++pDest, ++pIt)
    {
        pDest->nType = pIt->nType;
        pDest->tName.MoveFrom(pIt->tName);
    }
    for (Key_140B9CFA0* pIt = pDest, *pEnd = pData + nSize; pIt != pEnd; ++pIt)
    {
        if (!pIt->tName.bLocal)
        {
            char* pBuffer = pIt->tName.pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
    nSize = pDest - pData;
    return pFirst;
}
