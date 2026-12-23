struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct sub_0000000140C18190_String
{
    void* pData;                // 0x00
    void* pUnk08;               // 0x08
    long long nCapacity;        // 0x10, negative when the data is not owned
};

struct sub_0000000140C18190_Owned
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct sub_0000000140C18190_Message
{
    const void* pVtbl;                              // 0x00
    char aMembers[0x10];                            // 0x08
    sub_0000000140C18190_Owned* pOwned;             // 0x18
    char aRest[0x10];                               // 0x20
};

struct sub_0000000140C18190_Object
{
    void* pUnk00;                                   // 0x00
    sub_0000000140C18190_String tName;              // 0x08
    char aUnk20[0x10];                              // 0x20
    sub_0000000140C18190_Message tMessage;          // 0x30
    sub_0000000140C18190_String tValue;             // 0x60
};

extern const char g_00000001417CE390[];   // 0x00000001417CE390
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern sub_0000000140C18190_Message* g_0000000141E0F9B8;   // 0x0000000141E0F9B8
// iblis: differs the default instance of the message, compared with the member being destroyed
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// 0x0000000140C18190
void sub_0000000140C18190(sub_0000000140C18190_Object* pThis)
{
    if (pThis->tValue.nCapacity >= 0)
    {
        void* pData = pThis->tValue.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    sub_0000000140C18190_Message* pMessage = &pThis->tMessage;
    // non-original: the message's vtable store, written once per branch so it stays after the default-instance check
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
    if (pThis->tName.nCapacity >= 0)
    {
        void* pData = pThis->tName.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}
