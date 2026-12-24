// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_14014F310
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct sub_00000001406CB480_Object;
extern const char g_0000000141661590[];   // 0x0000000141661590
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern sub_00000001406CB480_Object* ItemRepaired_default_instance_;   // 0x0000000141CEDBE8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

// A member with an out-of-line destructor.
struct Member08_14014F310
{
    unsigned long long nFirst;

    ~Member08_14014F310()
    {
        sub_0000000140A02FE0((void*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_14014F310
{
    const void* pVtbl;   // 0x00

    ~Base_14014F310()
    {
        pVtbl = g_000000014167F0C8;
    }
};

// A generated message with 3 owned submessage(s).
struct Message_14014F310 : Base_14014F310
{
    Member08_14014F310 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_14014F310* pOwned18;   // 0x18
    Owned_14014F310* pOwned20;   // 0x20
    Owned_14014F310* pOwned28;   // 0x28
    char aPad30[0x10];

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_14014F310()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)ItemRepaired_default_instance_)
        {
            pVtbl = (char*)g_0000000141661590;
            if (pOwned18)
                pOwned18->DeletingDestructor(1);
            if (pOwned20)
                pOwned20->DeletingDestructor(1);
            if (pOwned28)
                pOwned28->DeletingDestructor(1);
        }
        else
            pVtbl = (char*)g_0000000141661590;
    }
};

// Destroys every message in [pFirst, pLast).
// 0x000000014014F310
void sub_000000014014F310(Message_14014F310* pFirst, Message_14014F310* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Message_14014F310();
    }
}
