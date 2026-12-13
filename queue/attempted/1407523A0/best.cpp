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

extern const char g_0000000141750D68[];   // 0x0000000141749D18

struct Object_1407523A0
{
    const void* pVtbl;              // 0x00
    void* p08;                      // 0x08
    int n10;                        // 0x10
    int n14;                        // 0x14
    int n18;                        // 0x18
    short w1C;                      // 0x1C
    int n20;                        // 0x20
};

// 0x00000001407523A0
Object_1407523A0* sub_00000001407523A0()
{
    Object_1407523A0* pObject = static_cast<Object_1407523A0*>(GetAllocator()->Alloc(0x28, 0x10));
    if (pObject)
    {
        pObject->pVtbl = g_0000000141750D68;
        pObject->p08 = nullptr;
        pObject->n14 = 0;
        pObject->n18 = 0;
        pObject->w1C = 0;
        pObject->n20 = 0;
        pObject->n10 = 0;
        return pObject;
    }
    return nullptr;
}
