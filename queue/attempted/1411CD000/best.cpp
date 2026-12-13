struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator new: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_00000001417D3E60[];   // 0x00000001417511C0

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Object_1411CD000
{
    Object_1411CD000()
    {
        pVtbl = g_00000001417D3E60;
        p08 = 0;
        n14 = 0;
        n18 = 0;
        n10 = 0;
    }

    const void* pVtbl;              // 0x00
    void* p08;                      // 0x08
    int n10;                        // 0x10
    int n14;                        // 0x14
    int n18;                        // 0x18
};

// Constructor, inlined into its only caller.
Object_1411CD000* Construct_1411CD000(void* pMemory)
{
    Object_1411CD000* pObject = static_cast<Object_1411CD000*>(pMemory);
    pObject->pVtbl = g_00000001417D3E60;
    pObject->p08 = 0;
    pObject->n14 = 0;
    pObject->n18 = 0;
    pObject->n10 = 0;
    return pObject;
}

// 0x00000001411CD000
Object_1411CD000* sub_00000001411CD000()
{
    void* pMemory = GetAllocator()->Alloc(0x20, 0x10);
    if (pMemory)
        return Construct_1411CD000(pMemory);
    return nullptr;
}
