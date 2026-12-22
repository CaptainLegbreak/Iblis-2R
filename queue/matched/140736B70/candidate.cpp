// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_140736B70
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct sub_0000000140736790_Object;
extern void* g_000000014174D7C8[];   // 0x000000014174D7C8
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern sub_0000000140736790_Object* ItemTransmogrified_default_instance_;   // 0x0000000141DDCDD8
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

// A member with an out-of-line destructor.
struct Member08_140736B70
{
    unsigned long long nFirst;

    ~Member08_140736B70()
    {
        sub_0000000140A7CCF0((void*)this);
    }
};

// A member with an out-of-line destructor.
struct Member28_140736B70
{
    unsigned long long nFirst;

    ~Member28_140736B70()
    {
        sub_0000000140724520((Array_140724520*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_140736B70
{
    const void* pVtbl;   // 0x00

    ~Base_140736B70()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 3 owned submessage(s).
struct Message_140736B70 : Base_140736B70
{
    Member08_140736B70 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_140736B70* pOwned18;   // 0x18
    Owned_140736B70* pOwned20;   // 0x20
    Member28_140736B70 tMember28;   // 0x28
    char aPad30[0x10];
    Owned_140736B70* pOwned40;   // 0x40

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_140736B70()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)ItemTransmogrified_default_instance_)
        {
            pVtbl = g_000000014174D7C8;
            if (pOwned18)
                pOwned18->DeletingDestructor(1);
            if (pOwned20)
                pOwned20->DeletingDestructor(1);
            if (pOwned40)
                pOwned40->DeletingDestructor(1);
        }
        else
            pVtbl = g_000000014174D7C8;
    }
};

// The complete destructor.
// 0x0000000140736B70
void sub_0000000140736B70(Message_140736B70* pMessage)
{
    pMessage->~Message_140736B70();
}
