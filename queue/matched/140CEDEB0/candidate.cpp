// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_140CEDEB0
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Deletable_0000000140CED280;
extern const char g_00000001416B8040[];   // 0x00000001416B8040
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern Deletable_0000000140CED280* SkillPointUsed_default_instance_;   // 0x0000000141CFC698
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820

// A member with an out-of-line destructor.
struct Member08_140CEDEB0
{
    unsigned long long nFirst;

    ~Member08_140CEDEB0()
    {
        sub_0000000140A02FE0((void*)this);
    }
};

// A member with an out-of-line destructor.
struct Member28_140CEDEB0
{
    unsigned long long nFirst;

    ~Member28_140CEDEB0()
    {
        sub_00000001406B4820((Array_1406B4820*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_140CEDEB0
{
    const void* pVtbl;   // 0x00

    ~Base_140CEDEB0()
    {
        pVtbl = g_000000014167F0C8;
    }
};

// A generated message with 6 owned submessage(s).
struct Message_140CEDEB0 : Base_140CEDEB0
{
    Member08_140CEDEB0 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_140CEDEB0* pOwned18;   // 0x18
    Owned_140CEDEB0* pOwned20;   // 0x20
    Member28_140CEDEB0 tMember28;   // 0x28
    char aPad30[0x10];
    Owned_140CEDEB0* pOwned40;   // 0x40
    Owned_140CEDEB0* pOwned48;   // 0x48
    Owned_140CEDEB0* pOwned50;   // 0x50
    Owned_140CEDEB0* pOwned58;   // 0x58

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_140CEDEB0()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)SkillPointUsed_default_instance_)
        {
            pVtbl = g_00000001416B8040;
            if (pOwned18)
                pOwned18->DeletingDestructor(1);
            if (pOwned20)
                pOwned20->DeletingDestructor(1);
            if (pOwned40)
                pOwned40->DeletingDestructor(1);
            if (pOwned48)
                pOwned48->DeletingDestructor(1);
            if (pOwned50)
                pOwned50->DeletingDestructor(1);
            if (pOwned58)
                pOwned58->DeletingDestructor(1);
        }
        else
            pVtbl = g_00000001416B8040;
    }
};

// The complete destructor.
// 0x0000000140CEDEB0
void sub_0000000140CEDEB0(Message_140CEDEB0* pMessage)
{
    pMessage->~Message_140CEDEB0();
}
