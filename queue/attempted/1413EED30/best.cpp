typedef unsigned long long size_t;

inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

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
extern const char g_0000000141808768[];   // 0x0000000141808768

// A string with a 16-byte inline buffer; the top bit of the capacity says the storage is not owned.
struct String_1413EED30
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    String_1413EED30()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
};

struct VtblHolder_1413EED30
{
    const void* pVtbl;
    VtblHolder_1413EED30(const void* pNewVtbl) { pVtbl = pNewVtbl; }
};

struct Object_1413EED30 : VtblHolder_1413EED30
{
    String_1413EED30 tName;                      // 0x08
    unsigned long long n30;                 // 0x30
    unsigned long long n38;                 // 0x38
    int n40;                             // 0x40

    Object_1413EED30() : VtblHolder_1413EED30(g_0000000141808768), n30(0), n38(0), n40(0) {}
};

// The make_shared block: the counts, then the object.
struct RefCount_1413EED30
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C

    RefCount_1413EED30() : nUses(1), nWeaks(1) { pVtbl = g_00000001417320F0; }
};

struct Block_1413EED30 : RefCount_1413EED30
{
    Object_1413EED30 tObject;                    // 0x10

    Block_1413EED30() {}
};

struct Shared_1413EED30
{
    Object_1413EED30* pObject;
    Block_1413EED30* pBlock;
};

// make_shared for the object: one allocation for the counts and the object, whose string starts empty.
// 0x00000001413EED30
Shared_1413EED30* sub_00000001413EED30(Shared_1413EED30* pResult)
{
    void* pMemory = GetAllocator()->Allocate(0x58, 0x10);
    Block_1413EED30* pBlock = nullptr;
    if (pMemory)
        pBlock = new (pMemory) Block_1413EED30();
    pResult->pBlock = pBlock;
    pResult->pObject = &pBlock->tObject;
    return pResult;
}
