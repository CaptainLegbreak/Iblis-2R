struct Child_4E9200
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool Slot3();
};

struct Owner_4E9200
{
    char pad0[0xD0];
    Child_4E9200* pChild;
};

// 0x00000001414E9200
bool sub_00000001414E9200(Owner_4E9200* pOwner)
{
    if (!pOwner->pChild)
        return true;
    pOwner->pChild->Slot1();
    return pOwner->pChild->Slot3();
}
