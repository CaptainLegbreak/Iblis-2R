typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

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

extern const char g_00000001417320F0[];   // 0x00000001417320F0
extern const char g_0000000141806500[];   // 0x0000000141806500

// A string with a 16-byte inline buffer; the top bit of the capacity marks inline storage.
struct String_1413FE130
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_1413FE130() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { aBuffer[0] = 0; }
};

// The shared object: a vtable, a name and three counters.
struct Object_1413FE130
{
    const void* pVtbl;                      // 0x00
    String_1413FE130 tName;                 // 0x08
    int n30;                                // 0x30
    int n34;                                // 0x34
    int n38;                                // 0x38

    Object_1413FE130() : pVtbl(g_0000000141806500), n34(0), n38(0) { n30 = 0; }
};

// make_shared's control block: vtable, use and weak counts, then the object itself.
struct RefCountBase_1413FE130
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C

    RefCountBase_1413FE130() : nUses(1), nWeaks(1) {}
};

struct Block_1413FE130 : RefCountBase_1413FE130
{
    Object_1413FE130 tObject;               // 0x10

    Block_1413FE130() { pVtbl = g_00000001417320F0; }
};

struct SharedPtr_1413FE130
{
    Object_1413FE130* pObject;
    Block_1413FE130* pRep;
};

// make_shared for the object, from the default allocator.
// 0x00000001413FE130
SharedPtr_1413FE130* sub_00000001413FE130(SharedPtr_1413FE130* pResult)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Block_1413FE130), 0x10);
    Block_1413FE130* pBlock = pMemory ? new (pMemory) Block_1413FE130() : nullptr;
    pResult->pRep = pBlock;
    pResult->pObject = &pBlock->tObject;
    return pResult;
}
