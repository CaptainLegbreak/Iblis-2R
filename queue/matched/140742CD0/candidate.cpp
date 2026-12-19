#include "D2R/Allocator.h"
// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_140742CD0
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

extern char g_000000014174F058[];   // 0x000000014174F058
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern void* g_0000000141DDCE28;   // 0x0000000141DDCE28
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// A member with an out-of-line destructor.
struct Member08_140742CD0
{
    unsigned long long nFirst;

    ~Member08_140742CD0()
    {
        sub_0000000140A7CCF0((void*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_140742CD0
{
    const void* pVtbl;   // 0x00

    ~Base_140742CD0()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 3 owned submessage(s).
struct Message_140742CD0 : Base_140742CD0
{
    Member08_140742CD0 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_140742CD0* pOwned18;   // 0x18
    Owned_140742CD0* pOwned20;   // 0x20
    Owned_140742CD0* pOwned28;   // 0x28

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_140742CD0()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)g_0000000141DDCE28)
        {
            pVtbl = g_000000014174F058;
            if (pOwned18)
                pOwned18->DeletingDestructor(1);
            if (pOwned20)
                pOwned20->DeletingDestructor(1);
            if (pOwned28)
                pOwned28->DeletingDestructor(1);
        }
        else
            pVtbl = g_000000014174F058;
    }
};

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x0000000140742CD0
Message_140742CD0* sub_0000000140742CD0(Message_140742CD0* pMessage, unsigned int nFlags)
{
    pMessage->~Message_140742CD0();
    if (nFlags & 1)
    {
        GetAllocator()->Free(pMessage);
    }
    return pMessage;
}
