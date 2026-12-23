// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_1404E9700
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

extern const char g_000000014174ED50[];   // 0x000000014174ED50
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern void* CharacterDeleted_default_instance_;   // 0x0000000141DDCE20
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// A member with an out-of-line destructor.
struct Member08_1404E9700
{
    unsigned long long nFirst;

    ~Member08_1404E9700()
    {
        sub_0000000140A7CCF0((void*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_1404E9700
{
    const void* pVtbl;   // 0x00

    ~Base_1404E9700()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 3 owned submessage(s).
struct Message_1404E9700 : Base_1404E9700
{
    Member08_1404E9700 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_1404E9700* pOwned18;   // 0x18
    Owned_1404E9700* pOwned20;   // 0x20
    Owned_1404E9700* pOwned28;   // 0x28
    char aPad30[0x10];

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_1404E9700()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)CharacterDeleted_default_instance_)
        {
            pVtbl = (char*)g_000000014174ED50;
            if (pOwned18)
                pOwned18->DeletingDestructor(1);
            if (pOwned20)
                pOwned20->DeletingDestructor(1);
            if (pOwned28)
                pOwned28->DeletingDestructor(1);
        }
        else
            pVtbl = (char*)g_000000014174ED50;
    }
};

// Destroys every message in [pFirst, pLast).
// 0x00000001404E9700
void sub_00000001404E9700(Message_1404E9700* pFirst, Message_1404E9700* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Message_1404E9700();
    }
}
