struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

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

// A heap string; its characters are freed only when the capacity is not negative.
struct ProtoString_14132B2C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~ProtoString_14132B2C0()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
// The shared empty string.
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_141105890
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

// A message with a oneof: case 1 holds a submessage, case 3 a string.
struct Message_141105890
{
    char pad00[0x18];
    void* pValue;                           // 0x18
    int nCase;                              // 0x20
};

// Clears the oneof: deletes whichever value it holds and resets the case.
// 0x0000000141105890
void sub_0000000141105890(Message_141105890* pThis)
{
    switch (pThis->nCase)
    {
    case 1:
        if (pThis->pValue)
            ((Owned_141105890*)pThis->pValue)->DeletingDestructor(1);
        break;
    case 3:
    {
        ProtoString_14132B2C0* pString = (ProtoString_14132B2C0*)pThis->pValue;
        if (pString)
        {
            pString->~ProtoString_14132B2C0();
            GetAllocator()->Free(pString);
        }
        break;
    }
    }
    pThis->nCase = 0;
}
