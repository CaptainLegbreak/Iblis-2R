// A scalar deleting destructor: destroys the member at +0x10 (a generated message: its fields, then its metadata),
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
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

struct Inner_1410EB1F0;
void sub_00000001411B7740(Inner_1410EB1F0* pInner);   // 0x00000001411B7740
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* g_00000001417D1BC0[];   // 0x00000001417D1BC0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Member
{
    const void* pVtbl;                      // 0x00
    char aMetadata[0x8];                    // 0x08
};
struct Object
{
    char unk0x00[0x10];
    Member tMember;                         // 0x10
};

// 0x00000001410ED230
Object* sub_00000001410ED230(Object* pObject, unsigned int nFlags)
{
    Member* pMember = &pObject->tMember;
    pMember->pVtbl = g_00000001417D1BC0;
    sub_00000001411B7740(reinterpret_cast<Inner_1410EB1F0*>(pMember));
    sub_0000000140A7CCF0(pMember->aMetadata);
    pMember->pVtbl = g_000000014176C5F0;
    if (nFlags & 1)
    {
        IAllocator* pAllocator = g_0000000141F2E780;
        if (!pAllocator)
        {
            g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
            pAllocator = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
            g_0000000141F2E780 = pAllocator;
        }
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
