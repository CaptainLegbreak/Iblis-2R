struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* g_00000001417E0AC0[];   // 0x00000001417E0AC0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Object;
// The member message's default instance.
extern Object* g_0000000141E0FF70;   // 0x0000000141E0FF70

struct Owned_1410F5730
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

// The member message: vtable, metadata, an owned submessage and a repeated field.
struct Message_1410F5730
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    char pad10[8];
    Owned_1410F5730* pOwned;                // 0x18
    unsigned long long aItems[1];           // 0x20
};

struct Holder_1410F5730
{
    void* pUnused00;                        // 0x00
    Message_1410F5730 tMessage;             // 0x08
};

// The scalar deleting destructor: destroys the member message, then frees the holder when bit 0 of the flags is set.
// 0x00000001410F5730
Holder_1410F5730* sub_00000001410F5730(Holder_1410F5730* pHolder, unsigned int nFlags)
{
    Message_1410F5730* pMessage = &pHolder->tMessage;
    // non-original: the vtable store, written once per branch so it lands after the default-instance compare
    if ((void*)pMessage != (void*)g_0000000141E0FF70)
    {
        pMessage->pVtbl = (const void*)g_00000001417E0AC0;
        if (pMessage->pOwned)
            pMessage->pOwned->DeletingDestructor(1);
    }
    else
        pMessage->pVtbl = (const void*)g_00000001417E0AC0;
    sub_0000000140724520((Array_140724520*)pMessage->aItems);
    sub_0000000140A7CCF0(&pMessage->pMetadata);
    pMessage->pVtbl = g_000000014176C5F0;
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pHolder)
            pAllocator->Free(pHolder);
    }
    return pHolder;
}
