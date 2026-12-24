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
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern void* g_00000001416E5C08[];   // 0x00000001416E5C08

// A vector whose storage may be borrowed (the top bit of the capacity), allocated on its own.
struct Vector_141142700
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    ~Vector_141142700()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    static void operator delete(void* pMemory) { GetAllocator()->Free(pMemory); }
};

// The base message: its destructor leaves the base vtable.
struct Base_141142700
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_141142700()
    {
        sub_0000000140A02FE0(aMetadata);
        pVtbl = g_000000014167F0C8;
    }
};

// A generated message with a oneof whose cases 4 and 5 hold a vector.
struct Message_141142700 : Base_141142700
{
    union
    {
        Vector_141142700* pValue4;
        Vector_141142700* pValue5;
    };                          // 0x18
    int nCase;                  // 0x20

    void clear_value()
    {
        switch (nCase)
        {
        case 4: if (pValue4) delete pValue4; break;
        case 5: if (pValue5) delete pValue5; break;
        case 0: break;
        }
        nCase = 0;
    }

    ~Message_141142700()
    {
        pVtbl = (const char*)g_00000001416E5C08;
        if (nCase != 0)
            clear_value();
    }
};

// Scalar deleting destructor: clears the oneof, destroys the base, then frees the message when asked.
// 0x0000000141142700
Message_141142700* sub_0000000141142700(Message_141142700* pMessage, unsigned int nFlags)
{
    pMessage->~Message_141142700();
    if (nFlags & 1)
        GetAllocator()->Free(pMessage);
    return pMessage;
}
