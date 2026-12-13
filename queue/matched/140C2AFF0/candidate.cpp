struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

void sub_0000000140085E30(char* pThis);   // 0x0000000140085E30
// iblis: differs the destructor takes only its object; the four-argument declarations come from other call sites
extern const char g_00000001418044C8[];   // 0x00000001418044C8

struct IOwner_140C2AFF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Release(unsigned int nId);   // +0x40
};

struct Object_140C2AFF0
{
    const void* pVtbl;                      // 0x00
    unsigned int nId;                       // 0x08
    IOwner_140C2AFF0* pOwner;               // 0x10
    char _unk0x18[0x08];
    char tMember[0x20];                     // 0x20
};

// Scalar deleting destructor (compiler-made in the original): destroys the member at +0x20, then runs the base
// destructor (the base vtable, and the id handed back to the owner), then frees the object when asked to.
// 0x0000000140C2AFF0
Object_140C2AFF0* sub_0000000140C2AFF0(Object_140C2AFF0* pObject, unsigned int nFlags)
{
    sub_0000000140085E30(pObject->tMember);
    pObject->pVtbl = g_00000001418044C8;
    pObject->pOwner->Release(pObject->nId);
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
