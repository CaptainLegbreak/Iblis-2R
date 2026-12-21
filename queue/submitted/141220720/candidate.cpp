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

struct Owned_141220720
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};
void sub_0000000140724520(void* pField);   // 0x0000000140724520
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern void* g_00000001417E06F0[];   // 0x00000001417E06F0

// A repeated scalar field: its storage goes back to the default allocator.
struct ScalarArray_141220720
{
    char pad00[8];
    void* pData;                            // 0x08

    ~ScalarArray_141220720()
    {
        void* pMemory = pData;
        IAllocator* pAllocator = GetAllocator();
        if (pMemory)
            pAllocator->Free(pMemory);
    }
};

struct Message_141220720
{
    const void* pVtbl;                      // 0x00
    char aMetadata[0x10];                   // 0x08
    Owned_141220720* pOwned;                // 0x18
    char aField20[0x10];                    // 0x20
    ScalarArray_141220720 tField30;         // 0x30
    char pad40[8];
    char aField48[0x10];                    // 0x48
};
extern Message_141220720* g_0000000141E0FF50;   // 0x0000000141E0FF50
// iblis: differs legacy source spelling; ABI-identical to the verified type

// Destructor of a generated message: deletes the owned submessage unless this is the default instance, then destroys
// the repeated fields (two through 0x140724520, one scalar array freed to the default allocator) and the metadata.
// 0x0000000141220720
void sub_0000000141220720(Message_141220720* pMessage)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pMessage != g_0000000141E0FF50)
    {
        pMessage->pVtbl = g_00000001417E06F0;
        if (pMessage->pOwned)
            pMessage->pOwned->DeletingDestructor(1);
    }
    else
        pMessage->pVtbl = g_00000001417E06F0;
    sub_0000000140724520(pMessage->aField48);
    pMessage->tField30.~ScalarArray_141220720();
    sub_0000000140724520(pMessage->aField20);
    sub_0000000140A7CCF0(pMessage->aMetadata);
    pMessage->pVtbl = g_000000014176C5F0;
}
