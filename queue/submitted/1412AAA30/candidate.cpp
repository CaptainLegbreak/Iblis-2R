struct Object_1412AAA30
{
    virtual void Destroy(int nFlags);
};

// Type-erased callable storage: the callable lives in the slot, or bit 0 tags a heap pointer to it.
struct Slot_1412AAA30
{
    union
    {
        void** pVtbl;
        unsigned long long nTagged;
    };
    unsigned char aStorage[0x20];

    void Reset();
};

void sub_000000014005EF70(Slot_1412AAA30* pSlot);   // 0x000000014005EF70
// iblis: differs called with the callable slot it releases; its definition names the slot by its tag word

inline void Slot_1412AAA30::Reset()
{
    Object_1412AAA30* pObject;
    if (*(unsigned char*)this & 1)
    {
        pObject = (Object_1412AAA30*)(nTagged & ~1ull);
        if (!pObject)
            return;
    }
    else
    {
        pObject = (Object_1412AAA30*)this;
    }
    pObject->Destroy(0);
    sub_000000014005EF70(this);
}

struct Payload_1412F4B00;
struct Client_141326950
{
    void sub_000000014136AA90(void* pTarget, Payload_1412F4B00& tHandler);   // 0x000000014136AA90
};
struct Part_1412AAA30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Finish();
    char pad008[0x40 - 0x08];
    int nPending;                           // 0x40
};
struct Owner_1412AAA30
{
    char pad000[0x88];
    Part_1412AAA30 tPart;                        // 0x88
};


// Runs what is pending in the owner's part with an empty callback, then finishes it.
// 0x00000001412AAA30
void sub_00000001412AAA30(Owner_1412AAA30* pOwner)
{
    if (pOwner->tPart.nPending)
    {
        Slot_1412AAA30 tCallback = {};
        tCallback.nTagged = 1;
        reinterpret_cast<Client_141326950*>(pOwner)->sub_000000014136AA90(&pOwner->tPart, reinterpret_cast<Payload_1412F4B00&>(tCallback));
        tCallback.Reset();
        Part_1412AAA30* pPart = &pOwner->tPart;
        pPart->Finish();
    }
}
