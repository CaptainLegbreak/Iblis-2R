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
extern char g_00000001418064A0[];   // 0x00000001418064A0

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

struct String_1413C7080
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[0x10];
    String_1413C7080() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000Full; *pData = 0; }
};

struct Base_1413C7080
{
    const void* pVtbl;              // 0x00
    Base_1413C7080() { pVtbl = g_00000001418064A0; }
};

struct Object_1413C7080 : Base_1413C7080
{
    String_1413C7080 tName;         // 0x08
    void* p30;                      // 0x30
    void* p38;                      // 0x38
    void* p40;                      // 0x40
    void* p48;                      // 0x48
    void* p50;                      // 0x50

    Object_1413C7080()
    {
        p30 = nullptr;
        p38 = nullptr;
        p40 = nullptr;
        p48 = nullptr;
        p50 = nullptr;
    }
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// Allocates and constructs a new object.
// 0x00000001413C7080
Object_1413C7080* sub_00000001413C7080()
{
    return new (GetAllocator()->Allocate(sizeof(Object_1413C7080), 0x10)) Object_1413C7080;
}
