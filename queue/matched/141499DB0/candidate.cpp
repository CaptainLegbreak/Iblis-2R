// mutable_ accessor of a sub-message field: marks it present and creates the sub-message on first use.
typedef unsigned long long size_t;
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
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

extern const char g_0000000141734C00[];   // 0x0000000141734C00

struct Sub_0000000141499DB0
{
    const void* pVTable;            // 0x00
    char* pData;                    // 0x08
    unsigned long long nCount;      // 0x10
    long long nCapacity;            // 0x18 (negative: storage not owned)
    char aInline[16];               // 0x20
    unsigned aHasBits[1];           // 0x30
    int nCachedSize;                // 0x34
    int n38;                        // 0x38
    int n3C;                        // 0x3C
    int n40;                        // 0x40
    int n44;                        // 0x44
    Sub_0000000141499DB0()
        : pVTable(g_0000000141734C00), pData(aInline), nCount(0), nCapacity((long long)0x800000000000000FULL)
    {
        *pData = 0;
        nCachedSize = 0;
        n38 = 0;
        n3C = 0;
        n40 = 0;
        n44 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
};

struct Message_0000000141499DB0
{
    char pad00[0x30];
    unsigned aHasBits[1];                   // 0x30
    char pad34[0x74];
    Sub_0000000141499DB0* pSub;             // 0xA8
};

// 0x0000000141499DB0
Sub_0000000141499DB0* sub_0000000141499DB0(Message_0000000141499DB0* pThis)
{
    pThis->aHasBits[0] |= 0x100000u;
    if (pThis->pSub == 0)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(Sub_0000000141499DB0), 0x10);
        pThis->pSub = pMemory ? new (pMemory) Sub_0000000141499DB0() : 0;
    }
    return pThis->pSub;
}
