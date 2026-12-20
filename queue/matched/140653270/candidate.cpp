struct Object_140653270
{
    virtual void Destroy(int nFlags);
};

struct sub_0000000140069E80_Slot;

void sub_000000014005F1C0(sub_0000000140069E80_Slot* pSlot);   // 0x000000014005F1C0
struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pTo, Storage_1400781C0* pFrom);   // 0x00000001400781C0

struct sub_0000000140069E80_Slot
{
    unsigned long long nTagged;             // 0x00

    Object_140653270* Get()
    {
        if (*(unsigned char*)this & 1)
            return (Object_140653270*)(nTagged & ~1ull);
        return (Object_140653270*)this;
    }

    void Reset()
    {
        Object_140653270* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0(this);
        }
    }

    ~sub_0000000140069E80_Slot() { Reset(); }

    sub_0000000140069E80_Slot& operator=(sub_0000000140069E80_Slot&& tOther)
    {
        if (&tOther != this)
        {
            Reset();
            sub_00000001400781C0(reinterpret_cast<Storage_1400781C0*>(&nTagged), reinterpret_cast<Storage_1400781C0*>(const_cast<unsigned long long*>(&tOther.nTagged)));
        }
        return *this;
    }
};

struct Owner_140653270
{
    char pad00[0x190];
    sub_0000000140069E80_Slot tSlot;        // 0x190
};

// Moves the given slot into the owner's slot; the by-value slot is destroyed on return.
// 0x0000000140653270
void sub_0000000140653270(Owner_140653270* pThis, sub_0000000140069E80_Slot tFrom)
{
    pThis->tSlot = static_cast<sub_0000000140069E80_Slot&&>(tFrom);
}
