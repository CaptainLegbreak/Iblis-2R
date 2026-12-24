// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_1406AB010
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Deletable_00000001406AA430;
extern char g_000000014165D1D0[];   // 0x000000014165D1D0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern Deletable_00000001406AA430* GameClientOpened_default_instance_;   // 0x0000000141CEDB20
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

// A member with an out-of-line destructor.
struct Member08_1406AB010
{
    unsigned long long nFirst;

    ~Member08_1406AB010()
    {
        sub_0000000140A02FE0((void*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_1406AB010
{
    const void* pVtbl;   // 0x00

    ~Base_1406AB010()
    {
        pVtbl = g_000000014167F0C8;
    }
};

// A generated message with 13 owned submessage(s).
struct Message_1406AB010 : Base_1406AB010
{
    Member08_1406AB010 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_1406AB010* pOwned18;   // 0x18
    Owned_1406AB010* pOwned20;   // 0x20
    Owned_1406AB010* pOwned28;   // 0x28
    Owned_1406AB010* pOwned30;   // 0x30
    Owned_1406AB010* pOwned38;   // 0x38
    Owned_1406AB010* pOwned40;   // 0x40
    Owned_1406AB010* pOwned48;   // 0x48
    Owned_1406AB010* pOwned50;   // 0x50
    Owned_1406AB010* pOwned58;   // 0x58
    Owned_1406AB010* pOwned60;   // 0x60
    Owned_1406AB010* pOwned68;   // 0x68
    Owned_1406AB010* pOwned70;   // 0x70
    Owned_1406AB010* pOwned78;   // 0x78

    // Deletes the submessages unless this is the default instance; the members and the base follow.
};

// The complete destructor, written out: the submessages, then the members and the base.
// 0x00000001406AB010
void sub_00000001406AB010(Message_1406AB010* pMessage)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if ((void*)pMessage != (void*)GameClientOpened_default_instance_)
    {
        pMessage->pVtbl = g_000000014165D1D0;
        if (pMessage->pOwned18)
            pMessage->pOwned18->DeletingDestructor(1);
        if (pMessage->pOwned20)
            pMessage->pOwned20->DeletingDestructor(1);
        if (pMessage->pOwned28)
            pMessage->pOwned28->DeletingDestructor(1);
        if (pMessage->pOwned30)
            pMessage->pOwned30->DeletingDestructor(1);
        if (pMessage->pOwned38)
            pMessage->pOwned38->DeletingDestructor(1);
        if (pMessage->pOwned40)
            pMessage->pOwned40->DeletingDestructor(1);
        if (pMessage->pOwned48)
            pMessage->pOwned48->DeletingDestructor(1);
        if (pMessage->pOwned50)
            pMessage->pOwned50->DeletingDestructor(1);
        if (pMessage->pOwned58)
            pMessage->pOwned58->DeletingDestructor(1);
        if (pMessage->pOwned60)
            pMessage->pOwned60->DeletingDestructor(1);
        if (pMessage->pOwned68)
            pMessage->pOwned68->DeletingDestructor(1);
        if (pMessage->pOwned70)
            pMessage->pOwned70->DeletingDestructor(1);
        if (pMessage->pOwned78)
            pMessage->pOwned78->DeletingDestructor(1);
    }
    else
        pMessage->pVtbl = g_000000014165D1D0;
    pMessage->tMember08.~Member08_1406AB010();
    pMessage->Base_1406AB010::~Base_1406AB010();
}
