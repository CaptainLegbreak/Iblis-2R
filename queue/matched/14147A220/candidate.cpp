// Returns a counted reference to the object at +0x20 through the hidden result pointer, adding a reference (virtual slot 1).
struct RefCounted141508860
{
    virtual void Slot0();
    virtual void AddRef();
};

struct RefPtr14147A220
{
    RefCounted141508860* pObject;
};

struct Owner14147A220
{
    char unk0x00[0x20];
    RefCounted141508860* pObject;   // +0x20
};

// 0x000000014147A220
RefPtr14147A220* sub_000000014147A220(Owner14147A220* pOwner, RefPtr14147A220* pResult)
{
    RefCounted141508860* pObject = pOwner->pObject;
    pResult->pObject = pObject;
    if (pObject)
        pObject->AddRef();
    return pResult;
}
