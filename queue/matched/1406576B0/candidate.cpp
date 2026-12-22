// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_1406576B0
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

extern const char g_000000014174F318[];   // 0x000000014174F318
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern void* MouseClick_default_instance_;   // 0x0000000141DDCE30
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// A member with an out-of-line destructor.
struct Member08_1406576B0
{
    unsigned long long nFirst;

    ~Member08_1406576B0()
    {
        sub_0000000140A7CCF0((void*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_1406576B0
{
    const void* pVtbl;   // 0x00

    ~Base_1406576B0()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 1 owned submessage(s).
struct Message_1406576B0 : Base_1406576B0
{
    Member08_1406576B0 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_1406576B0* pOwned18;   // 0x18
    char aPad20[0x20];

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_1406576B0()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)MouseClick_default_instance_)
        {
            pVtbl = g_000000014174F318;
            if (pOwned18)
                pOwned18->DeletingDestructor(1);
        }
        else
            pVtbl = g_000000014174F318;
    }
};

// Destroys every message in [pFirst, pLast).
// 0x00000001406576B0
void sub_00000001406576B0(Message_1406576B0* pFirst, Message_1406576B0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Message_1406576B0();
    }
}
