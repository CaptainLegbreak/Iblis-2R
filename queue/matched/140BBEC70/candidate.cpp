// Copy constructor of a reference-holding handle: takes the source's id and its object, adding a reference.
struct sub_0000000140BBEC70_Object
{
    virtual void Slot0();
    virtual void AddRef();
};

struct sub_0000000140BBEC70_Handle
{
    void* pLink;                            // +0x00
    unsigned int nMagic;                    // +0x08
    unsigned int nId;                       // +0x0C
    sub_0000000140BBEC70_Object* pObject;   // +0x10

    sub_0000000140BBEC70_Handle(const sub_0000000140BBEC70_Handle& tOther);
};

// 0x0000000140BBEC70
sub_0000000140BBEC70_Handle::sub_0000000140BBEC70_Handle(const sub_0000000140BBEC70_Handle& tOther)
    : pLink(nullptr), nMagic(0xAABBCCDD), nId(tOther.nId), pObject(tOther.pObject)
{
    if (pObject)
        pObject->AddRef();
}
