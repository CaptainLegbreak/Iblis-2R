struct Child_1406AF460
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Refresh();
    char unk0x08[0x50 - 0x08];
    bool bActive;                       // 0x50
};
struct Target_1406AF460;
struct Object_1406B2570
{
    char unk0x00[0x58];
    Child_1406AF460** ppChildren;       // 0x58
    unsigned long long nChildren;       // 0x60
    char unk0x68[0xC0 - 0x68];
    Target_1406AF460* pTarget;          // 0xC0
};
void sub_00000001406B2930(Object_1406B2570* pObject);   // 0x00000001406B2930
float sub_00000001406B1C80(Object_1406B2570* pObject);   // 0x00000001406B1C80
void sub_0000000140688CF0(Target_1406AF460* pTarget, float fValue, bool bFlag);   // 0x0000000140688CF0

// 0x00000001406AF460
void sub_00000001406AF460(Object_1406B2570* pObject)
{
    Child_1406AF460** ppEnd = pObject->ppChildren + pObject->nChildren;
    for (Child_1406AF460** ppChild = pObject->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bActive)
            (*ppChild)->Refresh();
    }
    if (!pObject->pTarget)
    {
        sub_00000001406B2930(pObject);
        Target_1406AF460* pTarget = pObject->pTarget;
        if (pTarget)
            sub_0000000140688CF0(pTarget, sub_00000001406B1C80(pObject), true);
    }
}
