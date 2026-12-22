struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140C60930
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10 (negative when the storage is not owned)

    ~String_140C60930()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Message_140C60930
{
    char unk0x00[0x18];
    String_140C60930* pString;                  // 0x18 (the oneof's member, whichever case is set)
    int nCase;                              // 0x20

    void Clear()
    {
        switch (nCase)
        {
        case 4:
            if (String_140C60930* pOld = pString)
            {
                pOld->~String_140C60930();
                GetAllocator()->Free(pOld);
            }
            break;
        case 5:
            if (String_140C60930* pOld = pString)
            {
                pOld->~String_140C60930();
                GetAllocator()->Free(pOld);
            }
            break;
        }
        nCase = 0;
    }
};

// Puts a value in the message's oneof as case 6, freeing the string that another case held.
// 0x0000000140C60930
void sub_0000000140C60930(Message_140C60930* pThis, String_140C60930* pValue)
{
    if (pThis->nCase != 6)
    {
        pThis->Clear();
        pThis->nCase = 6;
    }
    pThis->pString = pValue;
}
