struct Object_14130B660
{
    virtual void Destroy(bool bFree);
};

struct Holder_14130B660
{
    unsigned long long nStorage;    // 0x00

    bool IsSet() const
    {
        if (*(unsigned char*)&nStorage & 1)
        {
            return (nStorage & ~1ull) != 0;
        }
        return true;
    }

    Object_14130B660* Get()
    {
        return (*(unsigned char*)&nStorage & 1) ? (Object_14130B660*)(nStorage & ~1ull) : (Object_14130B660*)this;
    }
};

struct Owner_14130B660
{
    char pad0[0xC0];    // 0x00
    char aListC0[8];    // 0xC0
};

void sub_000000014113B310(void* pList);   // 0x000000014113B310
void sub_000000014005F1C0(Holder_14130B660* pHolder);   // 0x000000014005F1C0

// 0x000000014130B660
void sub_000000014130B660(Owner_14130B660* pOwner, Holder_14130B660* pHolder)
{
    sub_000000014113B310(pOwner->aListC0);
    Object_14130B660* pObject = pHolder->Get();
    if (pObject)
    {
        pObject->Destroy(false);
        sub_000000014005F1C0(pHolder);
    }
}
