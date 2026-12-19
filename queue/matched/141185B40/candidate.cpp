// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_141185B40
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Message_141185B40;
extern const char g_00000001417CB630[];   // 0x00000001417CB630
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern Message_141185B40* g_0000000141E0F940;   // 0x0000000141E0F940
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

// A member with an out-of-line destructor.
struct Member08_141185B40
{
    unsigned long long nFirst;

    ~Member08_141185B40()
    {
        sub_0000000140A7CCF0((void*)this);
    }
};

// A member with an out-of-line destructor.
struct Member30_141185B40
{
    unsigned long long nFirst;

    ~Member30_141185B40()
    {
        sub_0000000140724520((Array_140724520*)this);
    }
};

// A member with an out-of-line destructor.
struct Member48_141185B40
{
    unsigned long long nFirst;

    ~Member48_141185B40()
    {
        sub_0000000140724520((Array_140724520*)this);
    }
};

// A member with an out-of-line destructor.
struct Member60_141185B40
{
    unsigned long long nFirst;

    ~Member60_141185B40()
    {
        sub_0000000140724520((Array_140724520*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_141185B40
{
    const void* pVtbl;   // 0x00

    ~Base_141185B40()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 5 owned submessage(s).
struct Message_141185B40 : Base_141185B40
{
    Member08_141185B40 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_141185B40* pOwned18;   // 0x18
    Owned_141185B40* pOwned20;   // 0x20
    Owned_141185B40* pOwned28;   // 0x28
    Member30_141185B40 tMember30;   // 0x30
    char aPad38[0x10];
    Member48_141185B40 tMember48;   // 0x48
    char aPad50[0x10];
    Member60_141185B40 tMember60;   // 0x60
    char aPad68[0x10];
    Owned_141185B40* pOwned78;   // 0x78
    Owned_141185B40* pOwned80;   // 0x80

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_141185B40()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)g_0000000141E0F940)
        {
            pVtbl = g_00000001417CB630;
            if (pOwned18)
                pOwned18->DeletingDestructor(1);
            if (pOwned20)
                pOwned20->DeletingDestructor(1);
            if (pOwned28)
                pOwned28->DeletingDestructor(1);
            if (pOwned78)
                pOwned78->DeletingDestructor(1);
            if (pOwned80)
                pOwned80->DeletingDestructor(1);
        }
        else
            pVtbl = g_00000001417CB630;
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
inline IAllocator* GetAllocator_141185B40()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x0000000141185B40
Message_141185B40* sub_0000000141185B40(Message_141185B40* pMessage, unsigned int nFlags)
{
    pMessage->~Message_141185B40();
    if (nFlags & 1)
    {
        GetAllocator_141185B40()->Free(pMessage);
    }
    return pMessage;
}
