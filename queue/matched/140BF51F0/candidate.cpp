// Marks the object as rebuilt and replaces its owned object with a freshly created one, destroying the old one.
struct Owned_0000000140BF51F0
{
    virtual void DeletingDestructor(unsigned int nFlags);
};

struct OwnedPtr_0000000140BF51F0
{
    Owned_0000000140BF51F0* pObject;

    ~OwnedPtr_0000000140BF51F0()
    {
        if (pObject)
        {
            pObject->DeletingDestructor(1);
        }
    }

    OwnedPtr_0000000140BF51F0& operator=(OwnedPtr_0000000140BF51F0&& tOther)
    {
        Owned_0000000140BF51F0* pNew = tOther.pObject;
        tOther.pObject = 0;
        Owned_0000000140BF51F0* pOld = pObject;
        pObject = pNew;
        if (pOld)
        {
            pOld->DeletingDestructor(1);
        }
        return *this;
    }
};

OwnedPtr_0000000140BF51F0 sub_0000000140BF54A0();   // 0x0000000140BF54A0

struct Object_0000000140BF51F0
{
    char unk0x00[0x40];
    OwnedPtr_0000000140BF51F0 tOwned;   // 0x40
    bool bRebuilt;   // 0x48
};

// 0x0000000140BF51F0
void sub_0000000140BF51F0(Object_0000000140BF51F0* pThis)
{
    pThis->bRebuilt = true;
    pThis->tOwned = sub_0000000140BF54A0();
}
