struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0


// A vector of pointers; the top bit of the capacity word says the vector does not own its storage.
struct Vector_140A5C640
{
    void** pData;                               // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Assign(void** pFirst, void** pLast)
    {
        nSize = 0;
        unsigned long long nCount = pLast - pFirst;
        if (nCount > nCapacity || !bNotOwned)
        {
            pData = (void**)sub_0000000140BB4BD0()->Allocate(nCount * sizeof(void*), 16);
            nCapacity = nCount;
            bNotOwned = 0;
        }
        void** pDest = pData;
        for (; pFirst != pLast; ++pFirst, ++pDest)
            *pDest = *pFirst;
        nSize = nCount;
    }

    void MoveFrom(Vector_140A5C640& tOther);
};

// Takes over the other vector's storage when it owns it; otherwise copies its elements.
// 0x0000000140A5C640
void Vector_140A5C640::MoveFrom(Vector_140A5C640& tOther)
{
    if (!tOther.bNotOwned)
    {
        bNotOwned = 0;
        pData = tOther.pData;
        nSize = tOther.nSize;
        nCapacity = tOther.nCapacity;
        tOther.pData = nullptr;
        tOther.nSize = 0;
        tOther.nCapacity = 0;
    }
    else
    {
        Assign(tOther.pData, tOther.pData + tOther.nSize);
    }
}
