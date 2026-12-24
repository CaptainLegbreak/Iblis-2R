struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct sub_0000000140B9D4C0_String
{
    void* pData;                // 0x00
    void* pUnk08;               // 0x08
    long long nCapacity;        // 0x10, negative when the data is not owned
};

struct sub_0000000140B9D4C0_Owned
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Message
{
    const void* pVtbl;                              // 0x00
    char aMembers[0x10];                            // 0x08
    sub_0000000140B9D4C0_Owned* pOwned;             // 0x18
    char aRest[0x10];                               // 0x20
};

struct sub_0000000140B9D4C0_Object
{
    void* pUnk00;                                   // 0x00
    sub_0000000140B9D4C0_String tName;              // 0x08
    char aUnk20[0x10];                              // 0x20
    Message tMessage;          // 0x30
    sub_0000000140B9D4C0_String tValue;             // 0x60
};

extern void* g_00000001416E0F88[];   // 0x00000001416E0F88
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern Message* ChannelId_default_instance_;   // 0x0000000141D207F0
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

// 0x0000000140B9D4C0
void sub_0000000140B9D4C0(sub_0000000140B9D4C0_Object* pThis)
{
    if (pThis->tValue.nCapacity >= 0)
    {
        void* pData = pThis->tValue.pData;
        sub_0000000140B3AC60()->Free(pData);
    }
    Message* pMessage = &pThis->tMessage;
    // non-original: the message's vtable store, written once per branch so it stays after the default-instance check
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
    if (pThis->tName.nCapacity >= 0)
    {
        void* pData = pThis->tName.pData;
        sub_0000000140B3AC60()->Free(pData);
    }
}
