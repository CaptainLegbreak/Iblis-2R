// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_140183C70
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct sub_000000014073B180_Object;
extern const char g_000000014174E148[];   // 0x000000014174E148
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern sub_000000014073B180_Object* ItemRepaired_default_instance_;   // 0x0000000141DDCDF8
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// A member with an out-of-line destructor.
struct Member08_140183C70
{
    unsigned long long nFirst;

    ~Member08_140183C70()
    {
        sub_0000000140A7CCF0((void*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_140183C70
{
    const void* pVtbl;   // 0x00

    ~Base_140183C70()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 3 owned submessage(s).
struct Message_140183C70 : Base_140183C70
{
    Member08_140183C70 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_140183C70* pOwned18;   // 0x18
    Owned_140183C70* pOwned20;   // 0x20
    Owned_140183C70* pOwned28;   // 0x28
    char aPad30[0x10];

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_140183C70()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)ItemRepaired_default_instance_)
        {
            pVtbl = (char*)g_000000014174E148;
            if (pOwned18)
                pOwned18->DeletingDestructor(1);
            if (pOwned20)
                pOwned20->DeletingDestructor(1);
            if (pOwned28)
                pOwned28->DeletingDestructor(1);
        }
        else
            pVtbl = (char*)g_000000014174E148;
    }
};

// Destroys every message in [pFirst, pLast).
// 0x0000000140183C70
void sub_0000000140183C70(Message_140183C70* pFirst, Message_140183C70* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Message_140183C70();
    }
}
