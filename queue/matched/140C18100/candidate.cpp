struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Owned_0000000140C18100
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

// A generated message: vtable, metadata and has-bits, and an owned submessage.
struct Message_0000000140C18100
{
    const void* pVtbl;                      // 0x00
    char aMembers[0x10];                    // 0x08
    Owned_0000000140C18100* pOwned;         // 0x18
};
extern Message_0000000140C18100* g_0000000141E0F9B8;   // 0x0000000141E0F9B8
// iblis: differs the default instance of this message, compared with the object being destroyed
extern const char g_00000001417CE390[];   // 0x00000001417CE390
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Object_0000000140C18100
{
    char aHead[0x28];                       // 0x00
    char* pName;                            // 0x28
    unsigned long long nNameSize;           // 0x30
    long long nNameCapacity;                // 0x38, top bit set when the storage is not owned
    char aGap40[0x10];
    Message_0000000140C18100 tMessage;      // 0x50
};

// Destroys the object (its message, then its name) and frees it.
// 0x0000000140C18100
void sub_0000000140C18100(void* pContext, Object_0000000140C18100* pObject)
{
    Message_0000000140C18100* pMessage = &pObject->tMessage;
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pMessage != g_0000000141E0F9B8)
    {
        pMessage->pVtbl = g_00000001417CE390;
        if (pMessage->pOwned)
            pMessage->pOwned->DeletingDestructor(1);
    }
    else
        pMessage->pVtbl = g_00000001417CE390;
    sub_0000000140A7CCF0(&pMessage->aMembers[0x0]);
    pMessage->pVtbl = g_000000014176C5F0;
    if (pObject->nNameCapacity >= 0)
    {
        char* pName = pObject->pName;
        sub_0000000140BB4BD0()->Free(pName);
    }
    sub_0000000140BB4BD0()->Free(pObject);
}
