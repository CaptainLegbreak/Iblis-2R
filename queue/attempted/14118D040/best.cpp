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

extern const char g_00000001417CBE30[];   // 0x0000000141749D18

struct Object_14118D040
{
    const void* pVtbl;              // 0x00
    void* p08;
    void* p10;
    void* p18;
    bool b20;
};

// 0x000000014118D040
Object_14118D040* sub_000000014118D040()
{
    Object_14118D040* pObject = static_cast<Object_14118D040*>(GetAllocator()->Alloc(0x28, 0x10));
    if (pObject)
    {
        pObject->pVtbl = g_00000001417CBE30;
        pObject->p08 = nullptr;
        pObject->p10 = nullptr;
        pObject->b20 = false;
        pObject->p18 = nullptr;
        return pObject;
    }
    return nullptr;
}
