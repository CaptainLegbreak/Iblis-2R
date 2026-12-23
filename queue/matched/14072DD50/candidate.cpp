// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_14072DD50
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Deletable_000000014072CF60;
extern const char g_000000014174C638[];   // 0x000000014174C638
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern Deletable_000000014072CF60* BossKilled_default_instance_;   // 0x0000000141DDCDA8
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

// A member with an out-of-line destructor.
struct Member08_14072DD50
{
    unsigned long long nFirst;

    ~Member08_14072DD50()
    {
        sub_0000000140A7CCF0((void*)this);
    }
};

// A member with an out-of-line destructor.
struct Member20_14072DD50
{
    unsigned long long nFirst;

    ~Member20_14072DD50()
    {
        sub_0000000140724520((Array_140724520*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_14072DD50
{
    const void* pVtbl;   // 0x00

    ~Base_14072DD50()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 6 owned submessage(s).
struct Message_14072DD50 : Base_14072DD50
{
    Member08_14072DD50 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_14072DD50* pOwned18;   // 0x18
    Member20_14072DD50 tMember20;   // 0x20
    char aPad28[0x10];
    Owned_14072DD50* pOwned38;   // 0x38
    Owned_14072DD50* pOwned40;   // 0x40
    Owned_14072DD50* pOwned48;   // 0x48
    Owned_14072DD50* pOwned50;   // 0x50
    Owned_14072DD50* pOwned58;   // 0x58

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_14072DD50()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)BossKilled_default_instance_)
        {
            pVtbl = (char*)g_000000014174C638;
            if (pOwned18)
                pOwned18->DeletingDestructor(1);
            if (pOwned38)
                pOwned38->DeletingDestructor(1);
            if (pOwned40)
                pOwned40->DeletingDestructor(1);
            if (pOwned48)
                pOwned48->DeletingDestructor(1);
            if (pOwned50)
                pOwned50->DeletingDestructor(1);
            if (pOwned58)
                pOwned58->DeletingDestructor(1);
        }
        else
            pVtbl = (char*)g_000000014174C638;
    }
};

// The complete destructor.
// 0x000000014072DD50
void sub_000000014072DD50(Message_14072DD50* pMessage)
{
    pMessage->~Message_14072DD50();
}
