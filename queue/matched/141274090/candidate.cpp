// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_141274090
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Owner_141274DA0;
extern const char g_00000001417EBA98[];   // 0x00000001417EBA98
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern Owner_141274DA0* ConnectRequest_default_instance_;   // 0x0000000141E10298
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// A member with an out-of-line destructor.
struct Member08_141274090
{
    unsigned long long nFirst;

    ~Member08_141274090()
    {
        sub_0000000140A7CCF0((void*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_141274090
{
    const void* pVtbl;   // 0x00

    ~Base_141274090()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 3 owned submessage(s).
struct Message_141274090 : Base_141274090
{
    Member08_141274090 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_141274090* pOwned18;   // 0x18
    Owned_141274090* pOwned20;   // 0x20
    char aPad28[0x8];
    Owned_141274090* pOwned30;   // 0x30

    // Deletes the submessages unless this is the default instance; the members and the base follow.
};

// The complete destructor, written out: the submessages, then the members and the base.
// 0x0000000141274090
void sub_0000000141274090(Message_141274090* pMessage)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if ((void*)pMessage != (void*)ConnectRequest_default_instance_)
    {
        pMessage->pVtbl = g_00000001417EBA98;
        if (pMessage->pOwned18)
            pMessage->pOwned18->DeletingDestructor(1);
        if (pMessage->pOwned20)
            pMessage->pOwned20->DeletingDestructor(1);
        if (pMessage->pOwned30)
            pMessage->pOwned30->DeletingDestructor(1);
    }
    else
        pMessage->pVtbl = g_00000001417EBA98;
    pMessage->tMember08.~Member08_141274090();
    pMessage->Base_141274090::~Base_141274090();
}
