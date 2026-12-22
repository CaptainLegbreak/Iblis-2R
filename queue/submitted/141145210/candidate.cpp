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

struct String_141145210
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10 (negative when the storage is not owned)

    ~String_141145210()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Message_141145210
{
    char unk0x00[0x18];
    union
    {
        String_141145210* pString;              // 0x18 (cases 4 and 5)
        bool bValue;                            // 0x18 (case 1)
    };
    int nCase;                              // 0x20

    void Clear()
    {
        switch (nCase)
        {
        case 4:
            if (String_141145210* pOld = pString)
            {
                pOld->~String_141145210();
                GetAllocator()->Free(pOld);
            }
            break;
        case 5:
            if (String_141145210* pOld = pString)
            {
                pOld->~String_141145210();
                GetAllocator()->Free(pOld);
            }
            break;
        }
        nCase = 0;
    }
};

// Puts a flag in the message's oneof as case 1, freeing the string that another case held.
// 0x0000000141145210
void sub_0000000141145210(Message_141145210* pThis, bool bValue)
{
    if (pThis->nCase != 1)
    {
        pThis->Clear();
        pThis->nCase = 1;
    }
    pThis->bValue = bValue;
}
