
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

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}
struct Owned
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};
struct Message_14119DD40
{
    const void* pVtbl;                      // 0x00
    char aMembers[0x10];                    // 0x08
    Owned* pOwned;                          // 0x18
    void* pBuffer;                          // 0x20
};
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern const char g_00000001417CE248[];   // 0x00000001417CE248
extern Message_14119DD40* g_0000000141E0F9C8;   // 0x0000000141E0F9C8
// iblis: differs the default instance of this message, compared with the object being destroyed

static inline void FreeBuffer(void* pBuffer)
{
    IAllocator* pAllocator = GetAllocator();
    if (pBuffer)
        pAllocator->Free(pBuffer);
}

// Destructor of a generated message: deletes the owned submessage unless this is the default instance, frees its
// buffer, then destroys the members.
// 0x000000014119DD40
void sub_000000014119DD40(Message_14119DD40* pMessage)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pMessage != g_0000000141E0F9C8)
    {
        pMessage->pVtbl = g_00000001417CE248;
        if (pMessage->pOwned)
            pMessage->pOwned->DeletingDestructor(1);
    }
    else
        pMessage->pVtbl = g_00000001417CE248;
    FreeBuffer(pMessage->pBuffer);
    sub_0000000140A7CCF0(&pMessage->aMembers[0x0]);
    pMessage->pVtbl = g_000000014176C5F0;
}
