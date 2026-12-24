struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

extern const char g_000000014171B7B8[];   // 0x000000014171B7B8

struct sub_0000000141358B10_String
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    sub_0000000141358B10_String()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct sub_0000000141358B10_Object
{
    const void* pVtbl;                     // 0x00
    sub_0000000141358B10_String tName;     // 0x08
    void* p30;                             // 0x30

    sub_0000000141358B10_Object()
        : pVtbl((char*)g_000000014171B7B8), p30(0)
    {
    }
    // The class's allocation through the default allocator; it returns null on failure.
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

// Creates the object in memory from the default allocator (a factory's create).
// 0x0000000141358B10
sub_0000000141358B10_Object* sub_0000000141358B10()
{
    return new sub_0000000141358B10_Object;
}
