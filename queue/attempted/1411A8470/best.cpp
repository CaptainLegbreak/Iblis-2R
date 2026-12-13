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

extern const char g_00000001417CEAF0[];   // 0x0000000141749D18

struct Object_1411A8470
{
    const void* pVtbl;              // 0x00
    void* p08;                      // 0x08
    void* p10;                      // 0x10
    unsigned short w18;             // 0x18
};

// 0x00000001411A8470
Object_1411A8470* sub_00000001411A8470()
{
    Object_1411A8470* pObject = static_cast<Object_1411A8470*>(GetAllocator()->Alloc(0x20, 0x10));
    if (pObject)
    {
        pObject->p08 = nullptr;
        pObject->pVtbl = g_00000001417CEAF0;
        pObject->p10 = nullptr;
        pObject->w18 = 0;
        return pObject;
    }
    return nullptr;
}
