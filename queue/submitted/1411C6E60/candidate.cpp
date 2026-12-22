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
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern const char g_00000001417D31F8[];   // 0x00000001417D31F8

// A vector whose storage may be borrowed (the top bit of the capacity), allocated on its own.
struct Vector_1411C6E60
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    ~Vector_1411C6E60()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    static void operator delete(void* pMemory) { GetAllocator()->Free(pMemory); }
};

// The base message: its destructor leaves the base vtable.
struct Base_1411C6E60
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_1411C6E60()
    {
        sub_0000000140A7CCF0(aMetadata);
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with a oneof whose cases 4 and 5 hold a vector.
struct Message_1411C6E60 : Base_1411C6E60
{
    union
    {
        Vector_1411C6E60* pValue4;
        Vector_1411C6E60* pValue5;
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

    ~Message_1411C6E60()
    {
        pVtbl = g_00000001417D31F8;
        if (nCase != 0)
            clear_value();
    }
};

// Scalar deleting destructor: clears the oneof, destroys the base, then frees the message when asked.
// 0x00000001411C6E60
Message_1411C6E60* sub_00000001411C6E60(Message_1411C6E60* pMessage, unsigned int nFlags)
{
    pMessage->~Message_1411C6E60();
    if (nFlags & 1)
        GetAllocator()->Free(pMessage);
    return pMessage;
}
