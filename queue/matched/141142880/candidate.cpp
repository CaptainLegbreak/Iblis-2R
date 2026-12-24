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

struct String_141142880
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10 (negative when the storage is not owned)

    ~String_141142880()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Message_141142880
{
    char unk0x00[0x18];
    union
    {
        String_141142880* pFirst;           // 0x18 (oneof member, case 4)
        String_141142880* pSecond;          // 0x18 (oneof member, case 5)
    };
    int nCase;                              // 0x20
};

// Clears the message's oneof: frees whichever string member it holds, then marks the oneof empty.
// 0x0000000141142880
void sub_0000000141142880(Message_141142880* pThis)
{
    switch (pThis->nCase)
    {
    case 4:
        if (String_141142880* pString = pThis->pFirst)
        {
            pString->~String_141142880();
            GetAllocator()->Free(pString);
        }
        break;
    case 5:
        if (String_141142880* pString = pThis->pSecond)
        {
            pString->~String_141142880();
            GetAllocator()->Free(pString);
        }
        break;
    }
    pThis->nCase = 0;
}
