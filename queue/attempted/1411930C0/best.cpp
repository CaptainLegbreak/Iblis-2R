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

extern const char g_00000001417CCA40[];   // 0x0000000141749D18

struct Object_1411930C0
{
    const void* pVtbl;              // 0x00
    void* p08;
    int n10;
    char unk14[0x14];
};

// 0x00000001411930C0
Object_1411930C0* sub_00000001411930C0()
{
    Object_1411930C0* pObject = static_cast<Object_1411930C0*>(GetAllocator()->Alloc(0x28, 0x10));
    if (pObject)
    {
        pObject->pVtbl = g_00000001417CCA40;
        pObject->p08 = nullptr;
        pObject->n10 = 0;
        return pObject;
    }
    return nullptr;
}
