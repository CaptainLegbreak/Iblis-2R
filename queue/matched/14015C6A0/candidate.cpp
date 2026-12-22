// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_14015C6A0
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Deletable_0000000140737ED0;
extern const char g_000000014174DB80[];   // 0x000000014174DB80
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern Deletable_0000000140737ED0* KeybindingsUpdated_default_instance_;   // 0x0000000141DDCDE0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

// A member with an out-of-line destructor.
struct Member08_14015C6A0
{
    unsigned long long nFirst;

    ~Member08_14015C6A0()
    {
        sub_0000000140A7CCF0((void*)this);
    }
};

// A member with an out-of-line destructor.
struct Member20_14015C6A0
{
    unsigned long long nFirst;

    ~Member20_14015C6A0()
    {
        sub_0000000140724520((Array_140724520*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_14015C6A0
{
    const void* pVtbl;   // 0x00

    ~Base_14015C6A0()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 1 owned submessage(s).
struct Message_14015C6A0 : Base_14015C6A0
{
    Member08_14015C6A0 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_14015C6A0* pOwned18;   // 0x18
    Member20_14015C6A0 tMember20;   // 0x20
    char aPad28[0x18];

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_14015C6A0()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)KeybindingsUpdated_default_instance_)
        {
            pVtbl = g_000000014174DB80;
            if (pOwned18)
                pOwned18->DeletingDestructor(1);
        }
        else
            pVtbl = g_000000014174DB80;
    }
};

// Destroys every message in [pFirst, pLast).
// 0x000000014015C6A0
void sub_000000014015C6A0(Message_14015C6A0* pFirst, Message_14015C6A0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Message_14015C6A0();
    }
}
