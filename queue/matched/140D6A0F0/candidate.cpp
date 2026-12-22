// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_140D6A0F0
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Deletable_0000000140D697E0;
extern const char g_00000001417A3F88[];   // 0x00000001417A3F88
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern Deletable_0000000140D697E0* PlayerActivityChanged_default_instance_;   // 0x0000000141DEB888
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

// A member with an out-of-line destructor.
struct Member08_140D6A0F0
{
    unsigned long long nFirst;

    ~Member08_140D6A0F0()
    {
        sub_0000000140A7CCF0((void*)this);
    }
};

// A member with an out-of-line destructor.
struct Member28_140D6A0F0
{
    unsigned long long nFirst;

    ~Member28_140D6A0F0()
    {
        sub_0000000140724520((Array_140724520*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_140D6A0F0
{
    const void* pVtbl;   // 0x00

    ~Base_140D6A0F0()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 6 owned submessage(s).
struct Message_140D6A0F0 : Base_140D6A0F0
{
    Member08_140D6A0F0 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_140D6A0F0* pOwned18;   // 0x18
    Owned_140D6A0F0* pOwned20;   // 0x20
    Member28_140D6A0F0 tMember28;   // 0x28
    char aPad30[0x10];
    Owned_140D6A0F0* pOwned40;   // 0x40
    Owned_140D6A0F0* pOwned48;   // 0x48
    Owned_140D6A0F0* pOwned50;   // 0x50
    Owned_140D6A0F0* pOwned58;   // 0x58

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_140D6A0F0()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)PlayerActivityChanged_default_instance_)
        {
            pVtbl = g_00000001417A3F88;
            if (pOwned18)
                pOwned18->DeletingDestructor(1);
            if (pOwned20)
                pOwned20->DeletingDestructor(1);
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
            pVtbl = g_00000001417A3F88;
    }
};

// The complete destructor.
// 0x0000000140D6A0F0
void sub_0000000140D6A0F0(Message_140D6A0F0* pMessage)
{
    pMessage->~Message_140D6A0F0();
}
