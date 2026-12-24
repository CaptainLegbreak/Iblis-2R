struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();virtual void Slot3();virtual void Free(void*);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

inline void operator delete(void* p, unsigned long long) noexcept
{
    if (p)
        GetAllocator()->Free(p);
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

extern const char g_00000001417188D8[];   // 0x00000001417188D8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

// The unknown-fields buffer: freed through the engine allocator unless the capacity is negative.
struct Unknown_141330DC0
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    void Destroy()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// The base lite message: its destructor frees the unknown fields and leaves the base vtable.
struct Base_141330DC0
{
    const void* pVtbl;                      // 0x00
    Unknown_141330DC0 tUnknown;             // 0x08

    ~Base_141330DC0()
    {
        tUnknown.Destroy();
        pVtbl = g_000000014167F0C8;
    }
};

class Child_141330DC0
{
public:
    virtual void Delete(unsigned int nFlags);
};

struct Deletable_0000000141330320 : Base_141330DC0
{
    char aPad20[0x18];
    Child_141330DC0* pChild38;              // 0x38
    Child_141330DC0* pChild40;              // 0x40

    Child_141330DC0* pChild48;              // 0x48
    ~Deletable_0000000141330320() noexcept;
};
extern Deletable_0000000141330320* TerrorZonesEnabledPerDifficulty_default_instance_;   // 0x0000000141D21420

inline Deletable_0000000141330320::~Deletable_0000000141330320() noexcept
{
    if (this == TerrorZonesEnabledPerDifficulty_default_instance_)
        pVtbl = g_00000001417188D8;
    else
    {
        pVtbl = g_00000001417188D8;
        if (pChild38)
            pChild38->Delete(1);
        if (pChild40)
            pChild40->Delete(1);
        if (pChild48)
            pChild48->Delete(1);
    }
}

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x0000000141330DC0
Deletable_0000000141330320* sub_0000000141330DC0(Deletable_0000000141330320* pMessage, unsigned int nFlags) noexcept
{
    pMessage->~Deletable_0000000141330320();
    if (nFlags & 1)
    {
        operator delete(pMessage, sizeof(*pMessage));
    }
    return pMessage;
}
