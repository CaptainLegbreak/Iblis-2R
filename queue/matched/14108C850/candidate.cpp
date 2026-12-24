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

struct String_14108C850
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10 (negative when the storage is not owned)

    ~String_14108C850()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Message_14108C850
{
    char unk0x00[0x20];
    String_14108C850* pString;                  // 0x20 (the oneof's member, whichever case is set)
    int nCase;                              // 0x28

    void Clear()
    {
        switch (nCase)
        {
        case 11:
            if (String_14108C850* pOld = pString)
            {
                pOld->~String_14108C850();
                GetAllocator()->Free(pOld);
            }
            break;
        case 12:
            if (String_14108C850* pOld = pString)
            {
                pOld->~String_14108C850();
                GetAllocator()->Free(pOld);
            }
            break;
        case 13:
            if (String_14108C850* pOld = pString)
            {
                pOld->~String_14108C850();
                GetAllocator()->Free(pOld);
            }
            break;
        }
        nCase = 0;
    }
};

// Puts a value in the message's oneof as case 10, freeing the string that another case held.
// 0x000000014108C850
void sub_000000014108C850(Message_14108C850* pThis, String_14108C850* pValue)
{
    if (pThis->nCase != 10)
    {
        pThis->Clear();
        pThis->nCase = 10;
    }
    pThis->pString = pValue;
}
