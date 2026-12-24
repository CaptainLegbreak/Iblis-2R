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

struct String_140BE2640
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10 (negative when the storage is not owned)

    ~String_140BE2640()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Message_140BE2640
{
    char unk0x00[0x18];
    String_140BE2640* pString;                  // 0x18 (the oneof's member, whichever case is set)
    int nCase;                              // 0x20

    void Clear()
    {
        switch (nCase)
        {
        case 4:
            if (String_140BE2640* pOld = pString)
            {
                pOld->~String_140BE2640();
                GetAllocator()->Free(pOld);
            }
            break;
        case 5:
            if (String_140BE2640* pOld = pString)
            {
                pOld->~String_140BE2640();
                GetAllocator()->Free(pOld);
            }
            break;
        }
        nCase = 0;
    }
};

// Puts a value in the message's oneof as case 2, freeing the string that another case held.
// 0x0000000140BE2640
void sub_0000000140BE2640(Message_140BE2640* pThis, String_140BE2640* pValue)
{
    if (pThis->nCase != 2)
    {
        pThis->Clear();
        pThis->nCase = 2;
    }
    pThis->pString = pValue;
}
