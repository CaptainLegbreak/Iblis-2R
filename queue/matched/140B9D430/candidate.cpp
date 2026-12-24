struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Owned_0000000140B9D430
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

// A generated message: vtable, metadata and has-bits, and an owned submessage.
struct Message
{
    const void* pVtbl;                      // 0x00
    char aMembers[0x10];                    // 0x08
    Owned_0000000140B9D430* pOwned;         // 0x18
};
extern Message* ChannelId_default_instance_;   // 0x0000000141D207F0
extern void* g_00000001416E0F88[];   // 0x00000001416E0F88
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Object_0000000140B9D430
{
    char aHead[0x28];                       // 0x00
    char* pName;                            // 0x28
    unsigned long long nNameSize;           // 0x30
    long long nNameCapacity;                // 0x38, top bit set when the storage is not owned
    char aGap40[0x10];
    Message tMessage;      // 0x50
};

// Destroys the object (its message, then its name) and frees it.
// 0x0000000140B9D430
void sub_0000000140B9D430(void* pContext, Object_0000000140B9D430* pObject)
{
    Message* pMessage = &pObject->tMessage;
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pMessage != ChannelId_default_instance_)
    {
        pMessage->pVtbl = (const char*)g_00000001416E0F88;
        if (pMessage->pOwned)
            pMessage->pOwned->DeletingDestructor(1);
    }
    else
        pMessage->pVtbl = (const char*)g_00000001416E0F88;
    sub_0000000140A02FE0(&pMessage->aMembers[0x0]);
    pMessage->pVtbl = g_000000014167F0C8;
    if (pObject->nNameCapacity >= 0)
    {
        char* pName = pObject->pName;
        sub_0000000140B3AC60()->Free(pName);
    }
    sub_0000000140B3AC60()->Free(pObject);
}
