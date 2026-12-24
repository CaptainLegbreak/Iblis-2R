typedef unsigned long long size_t;
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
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

extern const char g_0000000141702BA8[];   // 0x0000000141702BA8

// A tree header whose empty state points its first and last links at itself.
struct Tree_0000000141213A90
{
    void* pRoot;                            // 0x00
    Tree_0000000141213A90* pFirst;          // 0x08
    Tree_0000000141213A90* pLast;           // 0x10
    bool bFlag;                             // 0x18
    unsigned long long nCount;              // 0x20

    Tree_0000000141213A90()
    {
        pFirst = this;
        pRoot = 0;
        bFlag = false;
        nCount = 0;
    }

    void ResetLast()
    {
        pLast = this;
    }
};

struct Object_0000000141213A90
{
    const void* pVtbl;                      // 0x00
    Tree_0000000141213A90 tTree;            // 0x08
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    int n50;                                // 0x50

    Object_0000000141213A90() : pVtbl(g_0000000141702BA8)
    {
        p30 = 0;
        p40 = 0;
        p48 = 0;
        n50 = 0;
        tTree.ResetLast();
        _ReadWriteBarrier();
        p38 = 0;
    }
};

// Creates the object in memory from the default allocator (its factory's create).
// 0x0000000141213A90
Object_0000000141213A90* sub_0000000141213A90()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Object_0000000141213A90), 0x10);
    return pMemory ? new (pMemory) Object_0000000141213A90() : 0;
}
