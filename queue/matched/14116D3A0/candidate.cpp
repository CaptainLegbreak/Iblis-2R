// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_14116D3A0
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Message_141171590;
extern void* g_00000001416ECF18[];   // 0x00000001416ECF18
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern Message_141171590* MemberRoleChangedNotification_default_instance_;   // 0x0000000141D20A88
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820

// A member with an out-of-line destructor.
struct Member08_14116D3A0
{
    unsigned long long nFirst;

    ~Member08_14116D3A0()
    {
        sub_0000000140A02FE0((void*)this);
    }
};

// A member with an out-of-line destructor.
struct Member30_14116D3A0
{
    unsigned long long nFirst;

    ~Member30_14116D3A0()
    {
        sub_00000001406B4820((Array_1406B4820*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_14116D3A0
{
    const void* pVtbl;   // 0x00

    ~Base_14116D3A0()
    {
        pVtbl = g_000000014167F0C8;
    }
};

// A generated message with 3 owned submessage(s).
struct Message_141171590 : Base_14116D3A0
{
    Member08_14116D3A0 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_14116D3A0* pOwned18;   // 0x18
    Owned_14116D3A0* pOwned20;   // 0x20
    Owned_14116D3A0* pOwned28;   // 0x28
    Member30_14116D3A0 tMember30;   // 0x30

    // Deletes the submessages unless this is the default instance; the members and the base follow.
};

// The complete destructor, written out: the submessages, then the members and the base.
// 0x000000014116D3A0
void sub_000000014116D3A0(Message_141171590* pMessage)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if ((void*)pMessage != (void*)MemberRoleChangedNotification_default_instance_)
    {
        pMessage->pVtbl = g_00000001416ECF18;
        if (pMessage->pOwned18)
            pMessage->pOwned18->DeletingDestructor(1);
        if (pMessage->pOwned20)
            pMessage->pOwned20->DeletingDestructor(1);
        if (pMessage->pOwned28)
            pMessage->pOwned28->DeletingDestructor(1);
    }
    else
        pMessage->pVtbl = g_00000001416ECF18;
    pMessage->tMember30.~Member30_14116D3A0();
    pMessage->tMember08.~Member08_14116D3A0();
    pMessage->Base_14116D3A0::~Base_14116D3A0();
}
