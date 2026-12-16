// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_141265400
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Deletable_0000000141262E60;
extern const char g_00000001417E9498[];   // 0x00000001417E9498
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern Deletable_0000000141262E60* g_0000000141E10210;   // 0x0000000141E10210
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

// A member with an out-of-line destructor.
struct Member08_141265400
{
    unsigned long long nFirst;

    ~Member08_141265400()
    {
        sub_0000000140A7CCF0((void*)this);
    }
};

// A member with an out-of-line destructor.
struct Member28_141265400
{
    unsigned long long nFirst;

    ~Member28_141265400()
    {
        sub_0000000140724520((Array_140724520*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_141265400
{
    const void* pVtbl;   // 0x00

    ~Base_141265400()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 2 owned submessage(s).
struct Message_141265400 : Base_141265400
{
    Member08_141265400 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_141265400* pOwned18;   // 0x18
    Owned_141265400* pOwned20;   // 0x20
    Member28_141265400 tMember28;   // 0x28

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_141265400()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)g_0000000141E10210)
        {
            pVtbl = g_00000001417E9498;
            if (pOwned18)
                pOwned18->DeletingDestructor(1);
            if (pOwned20)
                pOwned20->DeletingDestructor(1);
        }
        else
            pVtbl = g_00000001417E9498;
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
inline IAllocator* GetAllocator_141265400()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x0000000141265400
Message_141265400* sub_0000000141265400(Message_141265400* pMessage, unsigned int nFlags)
{
    pMessage->~Message_141265400();
    if (nFlags & 1)
    {
        GetAllocator_141265400()->Free(pMessage);
    }
    return pMessage;
}
