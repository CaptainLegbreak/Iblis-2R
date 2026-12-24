// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_1411EF6F0
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Owner_1411F0400;
extern const char g_00000001416FE318[];   // 0x00000001416FE318
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern Owner_1411F0400* ConnectRequest_default_instance_;   // 0x0000000141D210A0
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

// A member with an out-of-line destructor.
struct Member08_1411EF6F0
{
    unsigned long long nFirst;

    ~Member08_1411EF6F0()
    {
        sub_0000000140A02FE0((void*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_1411EF6F0
{
    const void* pVtbl;   // 0x00

    ~Base_1411EF6F0()
    {
        pVtbl = g_000000014167F0C8;
    }
};

// A generated message with 3 owned submessage(s).
struct Message_1411EF6F0 : Base_1411EF6F0
{
    Member08_1411EF6F0 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_1411EF6F0* pOwned18;   // 0x18
    Owned_1411EF6F0* pOwned20;   // 0x20
    char aPad28[0x8];
    Owned_1411EF6F0* pOwned30;   // 0x30

    // Deletes the submessages unless this is the default instance; the members and the base follow.
};

// The complete destructor, written out: the submessages, then the members and the base.
// 0x00000001411EF6F0
void sub_00000001411EF6F0(Message_1411EF6F0* pMessage)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if ((void*)pMessage != (void*)ConnectRequest_default_instance_)
    {
        pMessage->pVtbl = g_00000001416FE318;
        if (pMessage->pOwned18)
            pMessage->pOwned18->DeletingDestructor(1);
        if (pMessage->pOwned20)
            pMessage->pOwned20->DeletingDestructor(1);
        if (pMessage->pOwned30)
            pMessage->pOwned30->DeletingDestructor(1);
    }
    else
        pMessage->pVtbl = g_00000001416FE318;
    pMessage->tMember08.~Member08_1411EF6F0();
    pMessage->Base_1411EF6F0::~Base_1411EF6F0();
}
