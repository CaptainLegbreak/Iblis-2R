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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

struct Message_141133080;
struct Message_141133080
{
    void SharedDtor();   // 0x0000000141133080
};
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern void* g_00000001416E4408[];   // 0x00000001416E4408
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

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

// 0x0000000141068F50
Object* sub_0000000141068F50(Object* pObject, unsigned int nFlags)
{
    Member* pMember = &pObject->tMember;
    pMember->pVtbl = g_00000001416E4408;
    (reinterpret_cast<Message_141133080*>(pMember))->SharedDtor();
    sub_0000000140A02FE0(pMember->aMetadata);
    pMember->pVtbl = g_000000014167F0C8;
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
