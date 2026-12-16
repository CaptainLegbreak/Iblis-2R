// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_141263FE0
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Deletable_0000000141262E60;
extern const char g_00000001417E9400[];   // 0x00000001417E9400
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern Deletable_0000000141262E60* g_0000000141E10218;   // 0x0000000141E10218
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

// A member with an out-of-line destructor.
struct Member08_141263FE0
{
    unsigned long long nFirst;

    ~Member08_141263FE0()
    {
        sub_0000000140A7CCF0((void*)this);
    }
};

// A member with an out-of-line destructor.
struct Member28_141263FE0
{
    unsigned long long nFirst;

    ~Member28_141263FE0()
    {
        sub_0000000140724520((Array_140724520*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_141263FE0
{
    const void* pVtbl;   // 0x00

    ~Base_141263FE0()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 2 owned submessage(s).
struct Message_141263FE0 : Base_141263FE0
{
    Member08_141263FE0 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_141263FE0* pOwned18;   // 0x18
    Owned_141263FE0* pOwned20;   // 0x20
    Member28_141263FE0 tMember28;   // 0x28

    // Deletes the submessages unless this is the default instance; the members and the base follow.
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
inline IAllocator* GetAllocator_141263FE0()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// The scalar deleting destructor, written out: frees the message when bit 0 of nFlags is set.
// 0x0000000141263FE0
Message_141263FE0* sub_0000000141263FE0(Message_141263FE0* pMessage, unsigned int nFlags)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if ((void*)pMessage != (void*)g_0000000141E10218)
    {
        pMessage->pVtbl = g_00000001417E9400;
        if (pMessage->pOwned18)
            pMessage->pOwned18->DeletingDestructor(1);
        if (pMessage->pOwned20)
            pMessage->pOwned20->DeletingDestructor(1);
    }
    else
        pMessage->pVtbl = g_00000001417E9400;
    pMessage->tMember28.~Member28_141263FE0();
    pMessage->tMember08.~Member08_141263FE0();
    pMessage->Base_141263FE0::~Base_141263FE0();
    if (nFlags & 1)
    {
        GetAllocator_141263FE0()->Free(pMessage);
    }
    return pMessage;
}
