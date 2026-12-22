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
        nSize = 0;
        pData = aBuffer;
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

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

inline unsigned long long Handle_141440DF0(const Owner_140C1D7B0* pOwner)
{
    return pOwner->nHandle == (unsigned long long)-1 ? 0 : pOwner->nHandle;
}

// Looks up the registry's handle (one past it, 1 when unset); on success stores the value it found.
// 0x0000000141440DF0
bool sub_0000000141440DF0(unsigned long long* pValue)
{
    // non-original: __restrict, gives the original's order of loads and stores
    Owner_140C1D7B0* __restrict pOwner = reinterpret_cast<Owner_140C1D7B0*>(reinterpret_cast<char*>(sub_0000000140C062C0()) + 0x516430);
    Result_140C1D7B0 tResult;
    bool bFound = sub_0000000140C1D700(pOwner, Handle_141440DF0(pOwner) + 1, &tResult);
    if (bFound)
        *pValue = tResult.nValue;
    return bFound;
}
