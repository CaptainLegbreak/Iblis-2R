// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_140C19F60
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct sub_0000000140CE8220_Object;
extern const char g_00000001416B7000[];   // 0x00000001416B7000
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern sub_0000000140CE8220_Object* CharacterCreated_default_instance_;   // 0x0000000141CFC668
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

// A member with an out-of-line destructor.
struct Member08_140C19F60
{
    unsigned long long nFirst;

    ~Member08_140C19F60()
    {
        sub_0000000140A02FE0((void*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_140C19F60
{
    const void* pVtbl;   // 0x00

    ~Base_140C19F60()
    {
        pVtbl = g_000000014167F0C8;
    }
};

// A generated message with 3 owned submessage(s).
struct Message_140C19F60 : Base_140C19F60
{
    Member08_140C19F60 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_140C19F60* pOwned18;   // 0x18
    Owned_140C19F60* pOwned20;   // 0x20
    Owned_140C19F60* pOwned28;   // 0x28
    char aPad30[0x10];

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_140C19F60()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)CharacterCreated_default_instance_)
        {
            pVtbl = (char*)g_00000001416B7000;
            if (pOwned18)
                pOwned18->DeletingDestructor(1);
            if (pOwned20)
                pOwned20->DeletingDestructor(1);
            if (pOwned28)
                pOwned28->DeletingDestructor(1);
        }
        else
            pVtbl = (char*)g_00000001416B7000;
    }
};

// Destroys every message in [pFirst, pLast).
// 0x0000000140C19F60
void sub_0000000140C19F60(Message_140C19F60* pFirst, Message_140C19F60* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Message_140C19F60();
    }
}
