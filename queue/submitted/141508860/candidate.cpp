// Returns a counted reference to the object at +0x20 through the hidden result pointer, adding a reference (virtual slot 1).
struct RefCounted141508860
{
    virtual void Slot0();
    virtual void AddRef();
};

struct RefPtr141508860
{
    RefCounted141508860* pObject;
};

struct Owner141508860
{
    char unk0x00[0x20];
    RefCounted141508860* pObject;   // +0x20
};

// 0x0000000141508860
RefPtr141508860* sub_0000000141508860(Owner141508860* pOwner, RefPtr141508860* pResult)
{
    RefCounted141508860* pObject = pOwner->pObject;
    pResult->pObject = pObject;
    if (pObject)
        pObject->AddRef();
    return pResult;
}
