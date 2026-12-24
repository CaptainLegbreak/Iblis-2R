// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_140CF08B0
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Object_140CF0480;
extern const char g_00000001416B86C8[];   // 0x00000001416B86C8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern Object_140CF0480* LevelLandmarkReached_default_instance_;   // 0x0000000141CFC6A8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820

// A member with an out-of-line destructor.
struct Member08_140CF08B0
{
    unsigned long long nFirst;

    ~Member08_140CF08B0()
    {
        sub_0000000140A02FE0((void*)this);
    }
};

// A member with an out-of-line destructor.
struct Member20_140CF08B0
{
    unsigned long long nFirst;

    ~Member20_140CF08B0()
    {
        sub_00000001406B4820((Array_1406B4820*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_140CF08B0
{
    const void* pVtbl;   // 0x00

    ~Base_140CF08B0()
    {
        pVtbl = g_000000014167F0C8;
    }
};

// A generated message with 5 owned submessage(s).
struct Message_140CF08B0 : Base_140CF08B0
{
    Member08_140CF08B0 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_140CF08B0* pOwned18;   // 0x18
    Member20_140CF08B0 tMember20;   // 0x20
    char aPad28[0x10];
    Owned_140CF08B0* pOwned38;   // 0x38
    Owned_140CF08B0* pOwned40;   // 0x40
    Owned_140CF08B0* pOwned48;   // 0x48
    Owned_140CF08B0* pOwned50;   // 0x50

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_140CF08B0()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)LevelLandmarkReached_default_instance_)
        {
            pVtbl = g_00000001416B86C8;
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
        }
        else
            pVtbl = g_00000001416B86C8;
    }
};

// The complete destructor.
// 0x0000000140CF08B0
void sub_0000000140CF08B0(Message_140CF08B0* pMessage)
{
    pMessage->~Message_140CF08B0();
}
