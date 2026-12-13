extern void* g_000000014178C958[];   // 0x000000014178C958

struct Object_140C16910
{
    virtual void Destroy(int nFlags);
};

// Type-erased callable storage: the callable lives in the slot, or bit 0 tags a heap pointer to it.
struct Slot_140C16910
{
    union
    {
        void** pVtbl;
        unsigned long long nTagged;
    };
    unsigned char aStorage[0x20];

    void Reset();
};

void sub_000000014005F1C0(Slot_140C16910* pSlot);   // 0x000000014005F1C0
// iblis: differs called with the callable slot it releases; its definition names the slot by its tag word

struct Part_140C16910;
void sub_0000000140C67CB0(Part_140C16910* pPart, void* pKey, Slot_140C16910* pCallback);   // 0x0000000140C67CB0

struct Owner_140C16910
{
    char pad0000[0x70D0];
    unsigned char aPart[8];     // +0x70D0 (the part object starts here)
};

inline void Slot_140C16910::Reset()
{
    Object_140C16910* pObject;
    if (*(unsigned char*)this & 1)
    {
        pObject = (Object_140C16910*)(nTagged & ~1ull);
        if (!pObject)
            return;
    }
    else
    {
        pObject = (Object_140C16910*)this;
    }
    pObject->Destroy(0);
    sub_000000014005F1C0(this);
}

// Registers a callback for the key with the owner's part at +0x70D0, passing a stateless callable by slot.
// 0x0000000140C16910
void sub_0000000140C16910(Owner_140C16910* pOwner, void* pKey)
{
    Slot_140C16910 tCallback;
    tCallback.pVtbl = g_000000014178C958;
    sub_0000000140C67CB0(reinterpret_cast<Part_140C16910*>(pOwner->aPart), pKey, &tCallback);
    tCallback.Reset();
}
