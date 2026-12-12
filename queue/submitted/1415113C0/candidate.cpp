struct sub_00000001415113C0_Visitor
{
    virtual void v00();
    virtual void Visit(int nKind, float fValue);
};

struct sub_00000001415113C0_Object
{
    char unk0x00[0x08];     // +0x00
    float fValue;           // +0x08
    char unk0x0C[0x08];     // +0x0C
    bool bEnabled;          // +0x14
};

// 0x00000001415113C0
bool sub_00000001415113C0(sub_00000001415113C0_Object* pObject, sub_00000001415113C0_Visitor* pVisitor)
{
    if (!pObject->bEnabled)
    {
        return false;
    }

    pVisitor->Visit(1, pObject->fValue);
    return true;
}
