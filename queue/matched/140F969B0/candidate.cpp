struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Object_0000000140F969B0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x18 - 0x08];
    char tBase18[0x58 - 0x18];              // 0x18
    char tMember58[0x68 - 0x58];            // 0x58
    char tMember68[0x10];                   // 0x68
};

extern const char g_00000001417560E8[];   // 0x00000001417560E8

struct Array_140F97730;
void sub_0000000140F97730(Array_140F97730* pThis);   // 0x0000000140F97730
struct RefArray_1407E9A20;
void sub_00000001407E9A20(RefArray_1407E9A20* pArray);   // 0x00000001407E9A20
void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0

// Scalar deleting destructor: tears down the members at +0x68 and +0x58, drops to the base vtable, destroys the base part at +0x18, then frees through the default allocator when bit 0 is set.
// 0x0000000140F969B0
Object_0000000140F969B0* sub_0000000140F969B0(Object_0000000140F969B0* pThis, unsigned int nFlags)
{
    sub_0000000140F97730((Array_140F97730*)pThis->tMember68);
    sub_00000001407E9A20((RefArray_1407E9A20*)pThis->tMember58);
    pThis->pVtbl = g_00000001417560E8;
    sub_00000001407ECCF0(pThis->tBase18);
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
