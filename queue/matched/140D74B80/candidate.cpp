// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_140D74B80
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Object_140D74750;
extern const char g_00000001417A5C38[];   // 0x00000001417A5C38
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern Object_140D74750* LevelLandmarkReached_default_instance_;   // 0x0000000141DEB8D8
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

// A member with an out-of-line destructor.
struct Member08_140D74B80
{
    unsigned long long nFirst;

    ~Member08_140D74B80()
    {
        sub_0000000140A7CCF0((void*)this);
    }
};

// A member with an out-of-line destructor.
struct Member20_140D74B80
{
    unsigned long long nFirst;

    ~Member20_140D74B80()
    {
        sub_0000000140724520((Array_140724520*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_140D74B80
{
    const void* pVtbl;   // 0x00

    ~Base_140D74B80()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 5 owned submessage(s).
struct Message_140D74B80 : Base_140D74B80
{
    Member08_140D74B80 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_140D74B80* pOwned18;   // 0x18
    Member20_140D74B80 tMember20;   // 0x20
    char aPad28[0x10];
    Owned_140D74B80* pOwned38;   // 0x38
    Owned_140D74B80* pOwned40;   // 0x40
    Owned_140D74B80* pOwned48;   // 0x48
    Owned_140D74B80* pOwned50;   // 0x50

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_140D74B80()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)LevelLandmarkReached_default_instance_)
        {
            pVtbl = g_00000001417A5C38;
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
            pVtbl = g_00000001417A5C38;
    }
};

// The complete destructor.
// 0x0000000140D74B80
void sub_0000000140D74B80(Message_140D74B80* pMessage)
{
    pMessage->~Message_140D74B80();
}
