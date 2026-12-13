// Marks the object as rebuilt and replaces its owned object with a freshly created one, destroying the old one.
struct Owned_0000000140C70640
{
    virtual void DeletingDestructor(unsigned int nFlags);
};

struct OwnedPtr_0000000140C70640
{
    Owned_0000000140C70640* pObject;

    ~OwnedPtr_0000000140C70640()
    {
        if (pObject)
        {
            pObject->DeletingDestructor(1);
        }
    }

    OwnedPtr_0000000140C70640& operator=(OwnedPtr_0000000140C70640&& tOther)
    {
        Owned_0000000140C70640* pNew = tOther.pObject;
        tOther.pObject = 0;
        Owned_0000000140C70640* pOld = pObject;
        pObject = pNew;
        if (pOld)
        {
            pOld->DeletingDestructor(1);
        }
        return *this;
    }
};

OwnedPtr_0000000140C70640 sub_0000000140C708F0();   // 0x0000000140C708F0

struct Object_0000000140C70640
{
    char unk0x00[0x40];
    OwnedPtr_0000000140C70640 tOwned;   // 0x40
    bool bRebuilt;   // 0x48
};

// 0x0000000140C70640
void sub_0000000140C70640(Object_0000000140C70640* pThis)
{
    pThis->bRebuilt = true;
    pThis->tOwned = sub_0000000140C708F0();
}
