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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_0000000141805C40[];   // 0x0000000141805C40

struct sub_00000001413C45B0_String
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    sub_00000001413C45B0_String()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct sub_00000001413C45B0_Object
{
    const void* pVtbl;                     // 0x00
    sub_00000001413C45B0_String tName;     // 0x08
    void* p30;                             // 0x30

    sub_00000001413C45B0_Object()
        : pVtbl(g_0000000141805C40), p30(0)
    {
    }
    // The class's allocation through the default allocator; it returns null on failure.
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

// Creates the object in memory from the default allocator (a factory's create).
// 0x00000001413C45B0
sub_00000001413C45B0_Object* sub_00000001413C45B0()
{
    return new sub_00000001413C45B0_Object;
}
