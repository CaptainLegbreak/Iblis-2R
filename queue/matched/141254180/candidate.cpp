// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_141254180
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Deletable_0000000141252C90;
extern const char g_00000001417E69F8[];   // 0x00000001417E69F8
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern Deletable_0000000141252C90* g_0000000141E10140;   // 0x0000000141E10140
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

// A member with an out-of-line destructor.
struct Member08_141254180
{
    unsigned long long nFirst;

    ~Member08_141254180()
    {
        sub_0000000140A7CCF0((void*)this);
    }
};

// A member with an out-of-line destructor.
struct Member18_141254180
{
    unsigned long long nFirst;

    ~Member18_141254180()
    {
        sub_0000000140724520((Array_140724520*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_141254180
{
    const void* pVtbl;   // 0x00

    ~Base_141254180()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 1 owned submessage(s).
struct Message_141254180 : Base_141254180
{
    Member08_141254180 tMember08;   // 0x8
    char aPad10[0x8];
    Member18_141254180 tMember18;   // 0x18
    char aPad20[0x10];
    Owned_141254180* pOwned30;   // 0x30

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_141254180()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)g_0000000141E10140)
        {
            pVtbl = g_00000001417E69F8;
            if (pOwned30)
                pOwned30->DeletingDestructor(1);
        }
        else
            pVtbl = g_00000001417E69F8;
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
inline IAllocator* GetAllocator_141254180()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x0000000141254180
Message_141254180* sub_0000000141254180(Message_141254180* pMessage, unsigned int nFlags)
{
    pMessage->~Message_141254180();
    if (nFlags & 1)
    {
        GetAllocator_141254180()->Free(pMessage);
    }
    return pMessage;
}
