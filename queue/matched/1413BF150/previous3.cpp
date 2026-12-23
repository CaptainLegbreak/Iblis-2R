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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern const char g_00000001418057D8[];   // 0x00000001418057D8
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// The unknown-fields buffer: freed through the engine allocator unless the capacity is negative.
struct Unknown_1413BF150
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    void Destroy()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// The base lite message: its destructor frees the unknown fields and leaves the base vtable.
struct Base_1413BF150
{
    const void* pVtbl;                      // 0x00
    Unknown_1413BF150 tUnknown;             // 0x08

    ~Base_1413BF150()
    {
        tUnknown.Destroy();
        pVtbl = g_000000014176C5F0;
    }
};

class Child_1413BF150
{
public:
    virtual void Delete(unsigned int nFlags);
};

struct Deletable_00000001413BE6B0 : Base_1413BF150
{
    char aPad20[0x18];
    Child_1413BF150* pChild38;              // 0x38
    Child_1413BF150* pChild40;              // 0x40

    Child_1413BF150* pChild48;              // 0x48
    ~Deletable_00000001413BE6B0() noexcept;
};
extern Deletable_00000001413BE6B0* TerrorZonesEnabledPerDifficulty_default_instance_;   // 0x0000000141E10628
// iblis: differs the default instance, compared against this message

inline Deletable_00000001413BE6B0::~Deletable_00000001413BE6B0() noexcept
{
    if (this == TerrorZonesEnabledPerDifficulty_default_instance_)
        pVtbl = g_00000001418057D8;
    else
    {
        pVtbl = g_00000001418057D8;
        if (pChild38)
            pChild38->Delete(1);
        if (pChild40)
            pChild40->Delete(1);
        if (pChild48)
            pChild48->Delete(1);
    }
}

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x00000001413BF150
Deletable_00000001413BE6B0* sub_00000001413BF150(Deletable_00000001413BE6B0* pMessage, unsigned int nFlags) noexcept
{
    pMessage->~Deletable_00000001413BE6B0();
    if (nFlags & 1)
    {
        operator delete(pMessage, sizeof(*pMessage));
    }
    return pMessage;
}
