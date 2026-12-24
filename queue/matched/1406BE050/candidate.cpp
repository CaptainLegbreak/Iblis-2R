// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_1406BE050
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Deletable_00000001406BD260;
extern const char g_000000014165FA68[];   // 0x000000014165FA68
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern Deletable_00000001406BD260* BossKilled_default_instance_;   // 0x0000000141CEDB98
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820

// A member with an out-of-line destructor.
struct Member08_1406BE050
{
    unsigned long long nFirst;

    ~Member08_1406BE050()
    {
        sub_0000000140A02FE0((void*)this);
    }
};

// A member with an out-of-line destructor.
struct Member20_1406BE050
{
    unsigned long long nFirst;

    ~Member20_1406BE050()
    {
        sub_00000001406B4820((Array_1406B4820*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_1406BE050
{
    const void* pVtbl;   // 0x00

    ~Base_1406BE050()
    {
        pVtbl = g_000000014167F0C8;
    }
};

// A generated message with 6 owned submessage(s).
struct Message_1406BE050 : Base_1406BE050
{
    Member08_1406BE050 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_1406BE050* pOwned18;   // 0x18
    Member20_1406BE050 tMember20;   // 0x20
    char aPad28[0x10];
    Owned_1406BE050* pOwned38;   // 0x38
    Owned_1406BE050* pOwned40;   // 0x40
    Owned_1406BE050* pOwned48;   // 0x48
    Owned_1406BE050* pOwned50;   // 0x50
    Owned_1406BE050* pOwned58;   // 0x58

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_1406BE050()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)BossKilled_default_instance_)
        {
            pVtbl = (char*)g_000000014165FA68;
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
            pVtbl = (char*)g_000000014165FA68;
    }
};

// The complete destructor.
// 0x00000001406BE050
void sub_00000001406BE050(Message_1406BE050* pMessage)
{
    pMessage->~Message_1406BE050();
}
