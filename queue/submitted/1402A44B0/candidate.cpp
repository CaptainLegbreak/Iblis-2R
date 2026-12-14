// Copies every 0x781-byte record of a buffer into the destination array, then frees the buffer's storage if it owns it.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Record_00000001402A44B0
{
    char aData[0x781];
};

struct Buffer_00000001402A44B0
{
    Record_00000001402A44B0* pData;     // 0x00
    unsigned long long nCount;          // 0x08
    long long nCapacity;                // 0x10, negative: storage not owned
};

// 0x00000001402A44B0
void sub_00000001402A44B0(Buffer_00000001402A44B0* pBuffer, Record_00000001402A44B0* pDest)
{
    Record_00000001402A44B0* pEnd = pBuffer->pData + pBuffer->nCount;
    for (Record_00000001402A44B0* pRecord = pBuffer->pData; pRecord != pEnd; ++pDest, ++pRecord)
        *pDest = *pRecord;

    if (pBuffer->nCapacity >= 0)
    {
        void* pMemory = pBuffer->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pBuffer->pData = nullptr;
    }
}
