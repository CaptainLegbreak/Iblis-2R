// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_1406906E0
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

extern char g_000000014174F758[];   // 0x000000014174F758
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern void* g_0000000141DDCE38;   // 0x0000000141DDCE38
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// A member with an out-of-line destructor.
struct Member08_1406906E0
{
    unsigned long long nFirst;

    ~Member08_1406906E0()
    {
        sub_0000000140A7CCF0((void*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_1406906E0
{
    const void* pVtbl;   // 0x00

    ~Base_1406906E0()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 3 owned submessage(s).
struct Message_1406906E0 : Base_1406906E0
{
    Member08_1406906E0 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_1406906E0* pOwned18;   // 0x18
    Owned_1406906E0* pOwned20;   // 0x20
    Owned_1406906E0* pOwned28;   // 0x28
    char aPad30[0x8];

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_1406906E0()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)g_0000000141DDCE38)
        {
            pVtbl = g_000000014174F758;
            if (pOwned18)
                pOwned18->DeletingDestructor(1);
            if (pOwned20)
                pOwned20->DeletingDestructor(1);
            if (pOwned28)
                pOwned28->DeletingDestructor(1);
        }
        else
            pVtbl = g_000000014174F758;
    }
};

// Destroys every message in [pFirst, pLast).
// 0x00000001406906E0
void sub_00000001406906E0(Message_1406906E0* pFirst, Message_1406906E0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Message_1406906E0();
    }
}
