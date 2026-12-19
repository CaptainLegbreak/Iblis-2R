struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct String_14140C4A0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    String_14140C4A0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        pData[0] = 0;
    }
};
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

extern const char g_000000014180AFF0[];   // 0x000000014180AFF0

struct List_14140C4A0
{
    void* pData = nullptr;
    void* pEnd = nullptr;
    int nCount = 0;
};
struct Base_14140C4A0
{
    const void* pVtbl;                  // 0x00
    Base_14140C4A0() { pVtbl = g_000000014180AFF0; }
};
struct Object_14140C4A0 : Base_14140C4A0
{
    String_14140C4A0 tName;        // 0x08
    void* p30;                          // 0x30
    void* p38;                          // 0x38
    List_14140C4A0 tFirst;              // 0x40
    List_14140C4A0 tSecond;             // 0x58
    bool b70;                           // 0x70
    int n74;                            // 0x74

    Object_14140C4A0()
    {
        p30 = nullptr;
        p38 = nullptr;
        b70 = false;
        n74 = 0;
    }
};

// Allocates and constructs the object from the process allocator; null when the allocation fails.
// 0x000000014140C4A0
Object_14140C4A0* sub_000000014140C4A0()
{
    void* pMemory = GetAllocator()->Allocate(0x78, 0x10);
    return pMemory ? new (pMemory) Object_14140C4A0() : nullptr;
}
