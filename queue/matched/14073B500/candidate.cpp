// A submessage reached through its scalar deleting destructor in slot 0.
struct Owned_14073B500
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct sub_000000014073B180_Object;
extern char g_000000014174E148[];   // 0x000000014174E148
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern sub_000000014073B180_Object* g_0000000141DDCDF8;   // 0x0000000141DDCDF8
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// A member with an out-of-line destructor.
struct Member08_14073B500
{
    unsigned long long nFirst;

    ~Member08_14073B500()
    {
        sub_0000000140A7CCF0((void*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_14073B500
{
    const void* pVtbl;   // 0x00

    ~Base_14073B500()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 3 owned submessage(s).
struct Message_14073B500 : Base_14073B500
{
    Member08_14073B500 tMember08;   // 0x8
    char aPad10[0x8];
    Owned_14073B500* pOwned18;   // 0x18
    Owned_14073B500* pOwned20;   // 0x20
    Owned_14073B500* pOwned28;   // 0x28

    // Deletes the submessages unless this is the default instance; the members and the base follow.
    ~Message_14073B500()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)g_0000000141DDCDF8)
        {
            pVtbl = g_000000014174E148;
            if (pOwned18)
                pOwned18->DeletingDestructor(1);
            if (pOwned20)
                pOwned20->DeletingDestructor(1);
            if (pOwned28)
                pOwned28->DeletingDestructor(1);
        }
        else
            pVtbl = g_000000014174E148;
    }
};

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator_14073B500()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x000000014073B500
Message_14073B500* sub_000000014073B500(Message_14073B500* pMessage, unsigned int nFlags)
{
    pMessage->~Message_14073B500();
    if (nFlags & 1)
    {
        GetAllocator_14073B500()->Free(pMessage);
    }
    return pMessage;
}
