struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// A heap string; its characters are freed only when the capacity is not negative.
struct ProtoString_1413B9650
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~ProtoString_1413B9650()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
// The shared empty string.
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

// A message with a oneof: cases 11 to 13 hold strings, case 10 a 64-bit value.
struct Message_141110C30
{
    char pad00[0x20];
    union
    {
        ProtoString_1413B9650* pString;
        long long nValue;
    };                                      // 0x20
    int nCase;                              // 0x28
};

// Sets the oneof's 64-bit member, clearing whatever string it held before.
// 0x0000000141110C30
void sub_0000000141110C30(Message_141110C30* pThis, long long nValue)
{
    if (pThis->nCase != 10)
    {
        switch (pThis->nCase)
        {
        case 11:
        case 12:
        case 13:
        {
            ProtoString_1413B9650* pString = pThis->pString;
            if (pString)
            {
                pString->~ProtoString_1413B9650();
                GetAllocator()->Free(pString);
            }
            break;
        }
        }
        pThis->nCase = 10;
    }
    pThis->nValue = nValue;
}
