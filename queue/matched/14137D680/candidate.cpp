struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct String_14137D680
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    String_14137D680()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        pData[0] = 0;
    }
};
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

extern const char g_000000014171E280[];   // 0x000000014171E280

struct List_14137D680
{
    void* pData = nullptr;
    void* pEnd = nullptr;
    int nCount = 0;
};
struct Base_14137D680
{
    const void* pVtbl;                  // 0x00
    Base_14137D680() { pVtbl = g_000000014171E280; }
};
struct Object_14137D680 : Base_14137D680
{
    String_14137D680 tName;        // 0x08
    void* p30;                          // 0x30
    void* p38;                          // 0x38
    List_14137D680 tFirst;              // 0x40
    List_14137D680 tSecond;             // 0x58
    bool b70;                           // 0x70
    int n74;                            // 0x74

    Object_14137D680()
    {
        p30 = nullptr;
        p38 = nullptr;
        b70 = false;
        n74 = 0;
    }
};

// Allocates and constructs the object from the process allocator; null when the allocation fails.
// 0x000000014137D680
Object_14137D680* sub_000000014137D680()
{
    void* pMemory = GetAllocator()->Allocate(0x78, 0x10);
    return pMemory ? new (pMemory) Object_14137D680() : nullptr;
}
