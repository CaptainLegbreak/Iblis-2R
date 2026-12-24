// A scalar deleting destructor: destroys the member at +0x60 (its metadata), then the fields at +0x10,
// then operator delete through the default allocator (inlined).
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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510


struct Object14108FE20;
void sub_000000014108FE20(Object14108FE20* pObject);   // 0x000000014108FE20
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct Metadata_14109E5C0
{
    char aData[0x8];
};
struct Holder_14109E5C0
{
    char unk0x00[0x10];
    char aFields[0x50];                     // 0x10
    const void* pMemberVtbl;                // 0x60
    Metadata_14109E5C0 tMetadata;                     // 0x68
};

// 0x000000014109E5C0
Holder_14109E5C0* sub_000000014109E5C0(Holder_14109E5C0* pObject, unsigned int nFlags)
{
    // the member's vtable written through its metadata pointer: written as pObject->pVtbl the compiler proves the
    // object non-null and drops the original's null test before the free
    Metadata_14109E5C0* pMetadata = &pObject->tMetadata;
    reinterpret_cast<const void**>(pMetadata)[-1] = g_00000001416DE3E8;
    sub_0000000140A02FE0(pMetadata);
    reinterpret_cast<const void**>(pMetadata)[-1] = g_000000014167F0C8;
    sub_000000014108FE20((Object14108FE20*)pObject->aFields);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = g_pAllocator;
        if (!pAllocator)
        {
            g_DefaultAllocator.pVtbl = g_000000014169B820;
            pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
            g_pAllocator = pAllocator;
        }
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
