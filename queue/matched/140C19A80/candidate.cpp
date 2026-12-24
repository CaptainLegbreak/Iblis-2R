// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_140C19A80
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Object_140CEC0C0;
extern const char g_00000001416B7AE0[];   // 0x00000001416B7AE0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern Object_140CEC0C0* ItemSocketed_default_instance_;   // 0x0000000141CFC688
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

// A member with an out-of-line destructor.
struct Member08_140C19A80
{
    unsigned long long nFirst;

    ~Member08_140C19A80()
    {
        sub_0000000140A02FE0((void*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_140C19A80
{
    const void* pVtbl;   // 0x00

    ~Base_140C19A80()
    {
        pVtbl = g_000000014167F0C8;
    }
};

// A generated message with 3 owned submessage(s).
struct Message_140C19A80 : Base_140C19A80
{
    Member08_140C19A80 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_140C19A80* pOwned18;   // 0x18
    Owned_140C19A80* pOwned20;   // 0x20
    Owned_140C19A80* pOwned28;   // 0x28
    char aPad30[0x8];

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_140C19A80()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)ItemSocketed_default_instance_)
        {
            pVtbl = (char*)g_00000001416B7AE0;
            if (pOwned18)
                pOwned18->DeletingDestructor(1);
            if (pOwned20)
                pOwned20->DeletingDestructor(1);
            if (pOwned28)
                pOwned28->DeletingDestructor(1);
        }
        else
            pVtbl = (char*)g_00000001416B7AE0;
    }
};

// Destroys every message in [pFirst, pLast).
// 0x0000000140C19A80
void sub_0000000140C19A80(Message_140C19A80* pFirst, Message_140C19A80* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Message_140C19A80();
    }
}
