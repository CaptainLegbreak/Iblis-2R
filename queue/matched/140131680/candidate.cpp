// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_140131680
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Deletable_00000001406C81D0;
extern const char g_0000000141660FC8[];   // 0x0000000141660FC8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern Deletable_00000001406C81D0* KeybindingsUpdated_default_instance_;   // 0x0000000141CEDBD8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820

// A member with an out-of-line destructor.
struct Member08_140131680
{
    unsigned long long nFirst;

    ~Member08_140131680()
    {
        sub_0000000140A02FE0((void*)this);
    }
};

// A member with an out-of-line destructor.
struct Member20_140131680
{
    unsigned long long nFirst;

    ~Member20_140131680()
    {
        sub_00000001406B4820((Array_1406B4820*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_140131680
{
    const void* pVtbl;   // 0x00

    ~Base_140131680()
    {
        pVtbl = g_000000014167F0C8;
    }
};

// A generated message with 1 owned submessage(s).
struct Message_140131680 : Base_140131680
{
    Member08_140131680 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_140131680* pOwned18;   // 0x18
    Member20_140131680 tMember20;   // 0x20
    char aPad28[0x18];

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_140131680()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)KeybindingsUpdated_default_instance_)
        {
            pVtbl = g_0000000141660FC8;
            if (pOwned18)
                pOwned18->DeletingDestructor(1);
        }
        else
            pVtbl = g_0000000141660FC8;
    }
};

// Destroys every message in [pFirst, pLast).
// 0x0000000140131680
void sub_0000000140131680(Message_140131680* pFirst, Message_140131680* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Message_140131680();
    }
}
