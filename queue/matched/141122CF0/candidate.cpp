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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780


struct Object141114250;
void sub_0000000141114250(Object141114250* pObject);   // 0x0000000141114250
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Metadata_141122CF0
{
    char aData[0x8];
};
struct Holder_141122CF0
{
    char unk0x00[0x10];
    char aFields[0x50];                     // 0x10
    const void* pMemberVtbl;                // 0x60
    Metadata_141122CF0 tMetadata;                     // 0x68
};

// 0x0000000141122CF0
Holder_141122CF0* sub_0000000141122CF0(Holder_141122CF0* pObject, unsigned int nFlags)
{
    // the member's vtable written through its metadata pointer: written as pObject->pVtbl the compiler proves the
    // object non-null and drops the original's null test before the free
    Metadata_141122CF0* pMetadata = &pObject->tMetadata;
    reinterpret_cast<const void**>(pMetadata)[-1] = g_00000001417CBD98;
    sub_0000000140A7CCF0(pMetadata);
    reinterpret_cast<const void**>(pMetadata)[-1] = g_000000014176C5F0;
    sub_0000000141114250((Object141114250*)pObject->aFields);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = g_pAllocator;
        if (!pAllocator)
        {
            g_DefaultAllocator.pVtbl = g_0000000141788AB8;
            pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
            g_pAllocator = pAllocator;
        }
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
