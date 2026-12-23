// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_140C95890
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct sub_0000000140D6C4F0_Object;
extern const char g_00000001417A4588[];   // 0x00000001417A4588
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern sub_0000000140D6C4F0_Object* CharacterCreated_default_instance_;   // 0x0000000141DEB898
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// A member with an out-of-line destructor.
struct Member08_140C95890
{
    unsigned long long nFirst;

    ~Member08_140C95890()
    {
        sub_0000000140A7CCF0((void*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_140C95890
{
    const void* pVtbl;   // 0x00

    ~Base_140C95890()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 3 owned submessage(s).
struct Message_140C95890 : Base_140C95890
{
    Member08_140C95890 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_140C95890* pOwned18;   // 0x18
    Owned_140C95890* pOwned20;   // 0x20
    Owned_140C95890* pOwned28;   // 0x28
    char aPad30[0x10];

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_140C95890()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)CharacterCreated_default_instance_)
        {
            pVtbl = (char*)g_00000001417A4588;
            if (pOwned18)
                pOwned18->DeletingDestructor(1);
            if (pOwned20)
                pOwned20->DeletingDestructor(1);
            if (pOwned28)
                pOwned28->DeletingDestructor(1);
        }
        else
            pVtbl = (char*)g_00000001417A4588;
    }
};

// Destroys every message in [pFirst, pLast).
// 0x0000000140C95890
void sub_0000000140C95890(Message_140C95890* pFirst, Message_140C95890* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Message_140C95890();
    }
}
