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

struct String_14114CD30
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10 (negative when the storage is not owned)

    ~String_14114CD30()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Message_14114CD30
{
    char unk0x00[0x20];
    union
    {
        String_14114CD30* pFirst;           // 0x20 (oneof member, case 11)
        String_14114CD30* pSecond;          // 0x20 (oneof member, case 12)
        String_14114CD30* pThird;           // 0x20 (oneof member, case 13)
    };
    int nCase;                              // 0x28
};

// Clears the message's oneof: frees whichever string member it holds, then marks the oneof empty.
// 0x000000014114CD30
void sub_000000014114CD30(Message_14114CD30* pThis)
{
    switch (pThis->nCase)
    {
    case 11:
        if (String_14114CD30* pString = pThis->pFirst)
        {
            pString->~String_14114CD30();
            GetAllocator()->Free(pString);
        }
        break;
    case 12:
        if (String_14114CD30* pString = pThis->pSecond)
        {
            pString->~String_14114CD30();
            GetAllocator()->Free(pString);
        }
        break;
    case 13:
        if (String_14114CD30* pString = pThis->pThird)
        {
            pString->~String_14114CD30();
            GetAllocator()->Free(pString);
        }
        break;
    }
    pThis->nCase = 0;
}
