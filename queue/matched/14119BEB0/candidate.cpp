struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Owned_14119BEB0
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};
void sub_00000001406B4820(void* pField);   // 0x00000001406B4820
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern void* g_00000001416F3038[];   // 0x00000001416F3038

// A repeated scalar field: its storage goes back to the default allocator.
struct ScalarArray_14119BEB0
{
    char pad00[8];
    void* pData;                            // 0x08

    ~ScalarArray_14119BEB0()
    {
        void* pMemory = pData;
        IAllocator* pAllocator = GetAllocator();
        if (pMemory)
            pAllocator->Free(pMemory);
    }
};

struct Message141221330
{
    const void* pVtbl;                      // 0x00
    char aMetadata[0x10];                   // 0x08
    Owned_14119BEB0* pOwned;                // 0x18
    char aField20[0x10];                    // 0x20
    ScalarArray_14119BEB0 tField30;         // 0x30
    char pad40[8];
    char aField48[0x10];                    // 0x48
};
extern Message141221330* BatchSubscribeRequest_default_instance_;   // 0x0000000141D20D50

// Destructor of a generated message: deletes the owned submessage unless this is the default instance, then destroys
// the repeated fields (two through 0x1406B4820, one scalar array freed to the default allocator) and the metadata.
// 0x000000014119BEB0
void sub_000000014119BEB0(Message141221330* pMessage)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pMessage != BatchSubscribeRequest_default_instance_)
    {
        pMessage->pVtbl = g_00000001416F3038;
        if (pMessage->pOwned)
            pMessage->pOwned->DeletingDestructor(1);
    }
    else
        pMessage->pVtbl = g_00000001416F3038;
    sub_00000001406B4820(pMessage->aField48);
    pMessage->tField30.~ScalarArray_14119BEB0();
    sub_00000001406B4820(pMessage->aField20);
    sub_0000000140A02FE0(pMessage->aMetadata);
    pMessage->pVtbl = g_000000014167F0C8;
}
