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

extern const char g_00000001417F01D8[];   // 0x00000001417F01D8

// A tree header whose empty state points its first and last links at itself.
struct Tree_00000001412985E0
{
    void* pRoot;                            // 0x00
    Tree_00000001412985E0* pFirst;          // 0x08
    Tree_00000001412985E0* pLast;           // 0x10
    bool bFlag;                             // 0x18
    unsigned long long nCount;              // 0x20

    Tree_00000001412985E0()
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

struct Object_00000001412985E0
{
    const void* pVtbl;                      // 0x00
    Tree_00000001412985E0 tTree;            // 0x08
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    int n50;                                // 0x50

    Object_00000001412985E0() : pVtbl(g_00000001417F01D8)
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
// 0x00000001412985E0
Object_00000001412985E0* sub_00000001412985E0()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Object_00000001412985E0), 0x10);
    return pMemory ? new (pMemory) Object_00000001412985E0() : 0;
}
