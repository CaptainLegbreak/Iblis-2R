// Ported by tools/clone_port.py from the verified 0x000000014049CEC0 (sub_000000014049CEC0): the same code once relocations are masked.
// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_14049CEC0
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

extern const char g_0000000141662BA0[];   // 0x0000000141662BA0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct Deletable_00000001406D52A0;
extern Deletable_00000001406D52A0* ChangedInputMethod_default_instance_;   // 0x0000000141CEDC28
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

// A member with an out-of-line destructor.
struct Member08_14049CEC0
{
    unsigned long long nFirst;

    ~Member08_14049CEC0()
    {
        sub_0000000140A02FE0((void*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_14049CEC0
{
    const void* pVtbl;   // 0x00

    ~Base_14049CEC0()
    {
        pVtbl = g_000000014167F0C8;
    }
};

// A generated message with 3 owned submessage(s).
struct Message_14049CEC0 : Base_14049CEC0
{
    Member08_14049CEC0 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_14049CEC0* pOwned18;   // 0x18
    Owned_14049CEC0* pOwned20;   // 0x20
    Owned_14049CEC0* pOwned28;   // 0x28
    char aPad30[0x8];

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_14049CEC0()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)((void*)ChangedInputMethod_default_instance_))
        {
            pVtbl = (char*)g_0000000141662BA0;
            if (pOwned18)
                pOwned18->DeletingDestructor(1);
            if (pOwned20)
                pOwned20->DeletingDestructor(1);
            if (pOwned28)
                pOwned28->DeletingDestructor(1);
        }
        else
            pVtbl = (char*)g_0000000141662BA0;
    }
};

// Destroys every message in [pFirst, pLast).
// 0x0000000140620BC0
void sub_0000000140620BC0(Message_14049CEC0* pFirst, Message_14049CEC0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Message_14049CEC0();
    }
}
