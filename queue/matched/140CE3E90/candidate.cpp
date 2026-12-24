// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_140CE3E90
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Deletable_0000000140CE34D0;
extern const char g_00000001416B64A0[];   // 0x00000001416B64A0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern Deletable_0000000140CE34D0* CompletedRespec_default_instance_;   // 0x0000000141CFC648
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820

// A member with an out-of-line destructor.
struct Member08_140CE3E90
{
    unsigned long long nFirst;

    ~Member08_140CE3E90()
    {
        sub_0000000140A02FE0((void*)this);
    }
};

// A member with an out-of-line destructor.
struct Member30_140CE3E90
{
    unsigned long long nFirst;

    ~Member30_140CE3E90()
    {
        sub_00000001406B4820((Array_1406B4820*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_140CE3E90
{
    const void* pVtbl;   // 0x00

    ~Base_140CE3E90()
    {
        pVtbl = g_000000014167F0C8;
    }
};

// A generated message with 6 owned submessage(s).
struct Message_140CE3E90 : Base_140CE3E90
{
    Member08_140CE3E90 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_140CE3E90* pOwned18;   // 0x18
    Owned_140CE3E90* pOwned20;   // 0x20
    Owned_140CE3E90* pOwned28;   // 0x28
    Member30_140CE3E90 tMember30;   // 0x30
    char aPad38[0x10];
    Owned_140CE3E90* pOwned48;   // 0x48
    Owned_140CE3E90* pOwned50;   // 0x50
    Owned_140CE3E90* pOwned58;   // 0x58

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_140CE3E90()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)CompletedRespec_default_instance_)
        {
            pVtbl = g_00000001416B64A0;
            if (pOwned18)
                pOwned18->DeletingDestructor(1);
            if (pOwned20)
                pOwned20->DeletingDestructor(1);
            if (pOwned28)
                pOwned28->DeletingDestructor(1);
            if (pOwned48)
                pOwned48->DeletingDestructor(1);
            if (pOwned50)
                pOwned50->DeletingDestructor(1);
            if (pOwned58)
                pOwned58->DeletingDestructor(1);
        }
        else
            pVtbl = g_00000001416B64A0;
    }
};

// The complete destructor.
// 0x0000000140CE3E90
void sub_0000000140CE3E90(Message_140CE3E90* pMessage)
{
    pMessage->~Message_140CE3E90();
}
