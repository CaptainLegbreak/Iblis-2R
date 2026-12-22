// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_14117B200
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Owner_17BEC0;
extern char g_00000001417CBB50[];   // 0x00000001417CBB50
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern Owner_17BEC0* g_0000000141E0F928;   // 0x0000000141E0F928
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// A member with an out-of-line destructor.
struct Member08_14117B200
{
    unsigned long long nFirst;

    ~Member08_14117B200()
    {
        sub_0000000140A7CCF0((void*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_14117B200
{
    const void* pVtbl;   // 0x00

    ~Base_14117B200()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 5 owned submessage(s).
struct Message_14117B200 : Base_14117B200
{
    Member08_14117B200 tMember08;   // 0x8
    char aPad10[0x10];
    Owned_14117B200* pOwned20;   // 0x20
    Owned_14117B200* pOwned28;   // 0x28
    Owned_14117B200* pOwned30;   // 0x30
    Owned_14117B200* pOwned38;   // 0x38
    Owned_14117B200* pOwned40;   // 0x40

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_14117B200()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)g_0000000141E0F928)
        {
            pVtbl = g_00000001417CBB50;
            if (pOwned20)
                pOwned20->DeletingDestructor(1);
            if (pOwned28)
                pOwned28->DeletingDestructor(1);
            if (pOwned30)
                pOwned30->DeletingDestructor(1);
            if (pOwned38)
                pOwned38->DeletingDestructor(1);
            if (pOwned40)
                pOwned40->DeletingDestructor(1);
        }
        else
            pVtbl = g_00000001417CBB50;
    }
};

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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator_14117B200()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x000000014117B200
Message_14117B200* sub_000000014117B200(Message_14117B200* pMessage, unsigned int nFlags)
{
    pMessage->~Message_14117B200();
    if (nFlags & 1)
    {
        GetAllocator_14117B200()->Free(pMessage);
    }
    return pMessage;
}
