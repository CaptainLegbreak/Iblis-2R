// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_141187E40
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Message;
extern const char g_00000001417CBD00[];   // 0x00000001417CBD00
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern Message* g_0000000141E0F930;   // 0x0000000141E0F930
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// A member with an out-of-line destructor.
struct Member08_141187E40
{
    unsigned long long nFirst;

    ~Member08_141187E40()
    {
        sub_0000000140A7CCF0((void*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_141187E40
{
    const void* pVtbl;   // 0x00

    ~Base_141187E40()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 4 owned submessage(s).
struct Message_141187E40 : Base_141187E40
{
    Member08_141187E40 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_141187E40* pOwned18;   // 0x18
    Owned_141187E40* pOwned20;   // 0x20
    Owned_141187E40* pOwned28;   // 0x28
    Owned_141187E40* pOwned30;   // 0x30

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_141187E40()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)g_0000000141E0F930)
        {
            pVtbl = g_00000001417CBD00;
            if (pOwned18)
                pOwned18->DeletingDestructor(1);
            if (pOwned20)
                pOwned20->DeletingDestructor(1);
            if (pOwned28)
                pOwned28->DeletingDestructor(1);
            if (pOwned30)
                pOwned30->DeletingDestructor(1);
        }
        else
            pVtbl = g_00000001417CBD00;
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
inline IAllocator* GetAllocator_141187E40()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x0000000141187E40
Message_141187E40* sub_0000000141187E40(Message_141187E40* pMessage, unsigned int nFlags)
{
    pMessage->~Message_141187E40();
    if (nFlags & 1)
    {
        GetAllocator_141187E40()->Free(pMessage);
    }
    return pMessage;
}
