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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_141288C60
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10 (negative when the storage is not owned)

    ~String_141288C60()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Message_141288C60
{
    char unk0x00[0x38];
    union
    {
        String_141288C60* pFirst;           // 0x38 (oneof member, case 10)
        String_141288C60* pSecond;          // 0x38 (oneof member, case 11)
    };
    int nCase;                              // 0x40
};

// Clears the message's oneof: frees whichever string member it holds, then marks the oneof empty.
// 0x0000000141288C60
void sub_0000000141288C60(Message_141288C60* pThis)
{
    switch (pThis->nCase)
    {
    case 10:
        if (String_141288C60* pString = pThis->pFirst)
        {
            pString->~String_141288C60();
            GetAllocator()->Free(pString);
        }
        break;
    case 11:
        if (String_141288C60* pString = pThis->pSecond)
        {
            pString->~String_141288C60();
            GetAllocator()->Free(pString);
        }
        break;
    }
    pThis->nCase = 0;
}
