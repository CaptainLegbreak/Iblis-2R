// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_1411F2660
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Message_1411F5DD0;
extern void* g_00000001417DA178[];   // 0x00000001417DA178
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern Message_1411F5DD0* AttributeChangedNotification_default_instance_;   // 0x0000000141E0FCE8
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

// A member with an out-of-line destructor.
struct Member08_1411F2660
{
    unsigned long long nFirst;

    ~Member08_1411F2660()
    {
        sub_0000000140A7CCF0((void*)this);
    }
};

// A member with an out-of-line destructor.
struct Member30_1411F2660
{
    unsigned long long nFirst;

    ~Member30_1411F2660()
    {
        sub_0000000140724520((Array_140724520*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_1411F2660
{
    const void* pVtbl;   // 0x00

    ~Base_1411F2660()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 3 owned submessage(s).
struct Message_1411F2660 : Base_1411F2660
{
    Member08_1411F2660 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_1411F2660* pOwned18;   // 0x18
    Owned_1411F2660* pOwned20;   // 0x20
    Owned_1411F2660* pOwned28;   // 0x28
    Member30_1411F2660 tMember30;   // 0x30

    // Deletes the submessages unless this is the default instance; the members and the base follow.
};

// The complete destructor, written out: the submessages, then the members and the base.
// 0x00000001411F2660
void sub_00000001411F2660(Message_1411F2660* pMessage)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if ((void*)pMessage != (void*)AttributeChangedNotification_default_instance_)
    {
        pMessage->pVtbl = g_00000001417DA178;
        if (pMessage->pOwned18)
            pMessage->pOwned18->DeletingDestructor(1);
        if (pMessage->pOwned20)
            pMessage->pOwned20->DeletingDestructor(1);
        if (pMessage->pOwned28)
            pMessage->pOwned28->DeletingDestructor(1);
    }
    else
        pMessage->pVtbl = g_00000001417DA178;
    pMessage->tMember30.~Member30_1411F2660();
    pMessage->tMember08.~Member08_1411F2660();
    pMessage->Base_1411F2660::~Base_1411F2660();
}
