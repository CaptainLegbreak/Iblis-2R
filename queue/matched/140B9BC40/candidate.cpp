extern void* g_000000014169F948[];   // 0x000000014169F948

struct Object_140B9BC40
{
    virtual void Destroy(int nFlags);
};

// Type-erased callable storage: the callable lives in the slot, or bit 0 tags a heap pointer to it.
struct Slot_140B9BC40
{
    union
    {
        void** pVtbl;
        unsigned long long nTagged;
    };
    unsigned char aStorage[0x20];

    void Reset();
};

void sub_000000014005EF70(Slot_140B9BC40* pSlot);   // 0x000000014005EF70
// iblis: differs called with the callable slot it releases; its definition names the slot by its tag word

struct Part_140B9BC40;
void sub_0000000140BEC8A0(Part_140B9BC40* pPart, void* pKey, Slot_140B9BC40* pCallback);   // 0x0000000140BEC8A0

struct Owner_140B9BC40
{
    char pad0000[0x70D0];
    unsigned char aPart[8];     // +0x70D0 (the part object starts here)
};

inline void Slot_140B9BC40::Reset()
{
    Object_140B9BC40* pObject;
    if (*(unsigned char*)this & 1)
    {
        pObject = (Object_140B9BC40*)(nTagged & ~1ull);
        if (!pObject)
            return;
    }
    else
    {
        pObject = (Object_140B9BC40*)this;
    }
    pObject->Destroy(0);
    sub_000000014005EF70(this);
}

// Registers a callback for the key with the owner's part at +0x70D0, passing a stateless callable by slot.
// 0x0000000140B9BC40
void sub_0000000140B9BC40(Owner_140B9BC40* pOwner, void* pKey)
{
    Slot_140B9BC40 tCallback;
    tCallback.pVtbl = g_000000014169F948;
    sub_0000000140BEC8A0(reinterpret_cast<Part_140B9BC40*>(pOwner->aPart), pKey, &tCallback);
    tCallback.Reset();
}
