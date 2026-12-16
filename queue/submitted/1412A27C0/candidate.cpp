// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_1412A27C0
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Defaults_1412A38D0;
extern const char g_00000001417F0F68[];   // 0x00000001417F0F68
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern Defaults_1412A38D0* g_0000000141E10450;   // 0x0000000141E10450
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// A member with an out-of-line destructor.
struct Member08_1412A27C0
{
    unsigned long long nFirst;

    ~Member08_1412A27C0()
    {
        sub_0000000140A7CCF0((void*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_1412A27C0
{
    const void* pVtbl;   // 0x00

    ~Base_1412A27C0()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 2 owned submessage(s).
struct Message_1412A27C0 : Base_1412A27C0
{
    Member08_1412A27C0 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_1412A27C0* pOwned18;   // 0x18
    char aPad20[0x10];
    Owned_1412A27C0* pOwned30;   // 0x30

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_1412A27C0()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)g_0000000141E10450)
        {
            pVtbl = g_00000001417F0F68;
            if (pOwned18)
                pOwned18->DeletingDestructor(1);
            if (pOwned30)
                pOwned30->DeletingDestructor(1);
        }
        else
            pVtbl = g_00000001417F0F68;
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
inline IAllocator* GetAllocator_1412A27C0()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x00000001412A27C0
Message_1412A27C0* sub_00000001412A27C0(Message_1412A27C0* pMessage, unsigned int nFlags)
{
    pMessage->~Message_1412A27C0();
    if (nFlags & 1)
    {
        GetAllocator_1412A27C0()->Free(pMessage);
    }
    return pMessage;
}
