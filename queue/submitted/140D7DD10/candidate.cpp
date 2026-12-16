// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_140D7DD10
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

extern const void* const g_00000001417A7340[];   // 0x00000001417A7340
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern void* g_0000000141DEB900;   // 0x0000000141DEB900
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

// A member with an out-of-line destructor.
struct Member08_140D7DD10
{
    unsigned long long nFirst;

    ~Member08_140D7DD10()
    {
        sub_0000000140A7CCF0((void*)this);
    }
};

// A member with an out-of-line destructor.
struct Member20_140D7DD10
{
    unsigned long long nFirst;

    ~Member20_140D7DD10()
    {
        sub_0000000140724520((Array_140724520*)this);
    }
};

// A member with an out-of-line destructor.
struct Member38_140D7DD10
{
    unsigned long long nFirst;

    ~Member38_140D7DD10()
    {
        sub_0000000140724520((Array_140724520*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_140D7DD10
{
    const void* pVtbl;   // 0x00

    ~Base_140D7DD10()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 2 owned submessage(s).
struct Message_140D7DD10 : Base_140D7DD10
{
    Member08_140D7DD10 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_140D7DD10* pOwned18;   // 0x18
    Member20_140D7DD10 tMember20;   // 0x20
    char aPad28[0x10];
    Member38_140D7DD10 tMember38;   // 0x38
    char aPad40[0x20];
    Owned_140D7DD10* pOwned60;   // 0x60

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_140D7DD10()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)g_0000000141DEB900)
        {
            pVtbl = g_00000001417A7340;
            if (pOwned18)
                pOwned18->DeletingDestructor(1);
            if (pOwned60)
                pOwned60->DeletingDestructor(1);
        }
        else
            pVtbl = g_00000001417A7340;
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
inline IAllocator* GetAllocator_140D7DD10()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x0000000140D7DD10
Message_140D7DD10* sub_0000000140D7DD10(Message_140D7DD10* pMessage, unsigned int nFlags)
{
    pMessage->~Message_140D7DD10();
    if (nFlags & 1)
    {
        GetAllocator_140D7DD10()->Free(pMessage);
    }
    return pMessage;
}
