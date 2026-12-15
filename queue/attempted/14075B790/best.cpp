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
extern const char g_00000001417521C0[];   // 0x00000001417521C0
extern void* g_0000000141DEAF58;   // 0x0000000141DEAF58
void sub_0000000140713320();   // 0x0000000140713320
struct Object_14075B790
{
    const void* pVtbl;
    void* p08;
    void* p10;
    void* p18;
    void* p20;
    void* p28;
};

// Allocates and constructs a 0x30-byte object (16-byte aligned); returns null if the allocation fails.
// 0x000000014075B790
Object_14075B790* sub_000000014075B790()
{
    Object_14075B790* pObject = (Object_14075B790*)GetAllocator()->Alloc(0x30, 0x10);
    Object_14075B790* pResult = 0;
    if (pObject) {
        pObject->pVtbl = g_00000001417521C0;
        pObject->p08 = 0;
        sub_0000000140713320();
        pObject->p10 = 0;
        pObject->p18 = g_0000000141DEAF58;
        pObject->p20 = 0;
        pObject->p28 = 0;
        pResult = pObject;
    }
    return pResult;
}
