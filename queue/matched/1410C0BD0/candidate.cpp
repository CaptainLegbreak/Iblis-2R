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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1410C0BD0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10 (negative when the storage is not owned)

    ~String_1410C0BD0()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Message_1410C0BD0
{
    char unk0x00[0x18];
    union
    {
        String_1410C0BD0* pString;              // 0x18 (cases 4 and 5)
        bool bValue;                            // 0x18 (case 1)
    };
    int nCase;                              // 0x20

    void Clear()
    {
        switch (nCase)
        {
        case 4:
            if (String_1410C0BD0* pOld = pString)
            {
                pOld->~String_1410C0BD0();
                GetAllocator()->Free(pOld);
            }
            break;
        case 5:
            if (String_1410C0BD0* pOld = pString)
            {
                pOld->~String_1410C0BD0();
                GetAllocator()->Free(pOld);
            }
            break;
        }
        nCase = 0;
    }
};

// Puts a flag in the message's oneof as case 1, freeing the string that another case held.
// 0x00000001410C0BD0
void sub_00000001410C0BD0(Message_1410C0BD0* pThis, bool bValue)
{
    if (pThis->nCase != 1)
    {
        pThis->Clear();
        pThis->nCase = 1;
    }
    pThis->bValue = bValue;
}
