struct sub_0000000141482D80_Visitor
{
    virtual void v00();
    virtual void Visit(int nKind, float fValue);
};

struct sub_0000000141482D80_Object
{
    char unk0x00[0x08];     // +0x00
    float fValue;           // +0x08
    char unk0x0C[0x08];     // +0x0C
    bool bEnabled;          // +0x14
};

// 0x0000000141482D80
bool sub_0000000141482D80(sub_0000000141482D80_Object* pObject, sub_0000000141482D80_Visitor* pVisitor)
{
    if (!pObject->bEnabled)
    {
        return false;
    }

    pVisitor->Visit(1, pObject->fValue);
    return true;
}
