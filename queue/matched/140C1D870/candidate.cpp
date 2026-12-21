struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String60_140C1D7B0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: pData is the local buffer
    char aBuffer[0x40];                     // 0x18

    String60_140C1D7B0()
    {
        pData = aBuffer;
        nSize = 0;
        aBuffer[0] = 0;
        nCapacity = (long long)0x800000000000003C;
    }
    ~String60_140C1D7B0()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Result_140C1D7B0
{
    unsigned long long nUnknown;            // 0x00
    unsigned long long nValue;              // 0x08
    unsigned long long nCount;              // 0x10
    String60_140C1D7B0 tText;               // 0x18

    Result_140C1D7B0() : nCount(0) {}
};

struct Owner_140C1D7B0
{
    char aUnk00[0x18];
    unsigned long long nHandle;             // 0x18, -1 when unset
};

bool sub_0000000140C1D700(Owner_140C1D7B0* pThis, unsigned long long nHandle, Result_140C1D7B0* pResult);   // 0x0000000140C1D700

// Looks up the owner's handle (0 when unset); on success stores the end of the range.
// 0x0000000140C1D870
bool sub_0000000140C1D870(Owner_140C1D7B0* pThis, unsigned long long* pEnd)
{
    Result_140C1D7B0 tResult;
    bool bFound = sub_0000000140C1D700(pThis, pThis->nHandle == (unsigned long long)-1 ? 0 : pThis->nHandle, &tResult);
    if (bFound)
        *pEnd = tResult.nCount;
    return bFound;
}
