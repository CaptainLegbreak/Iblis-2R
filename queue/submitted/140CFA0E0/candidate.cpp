// Sets the volume (or ratio) of the component at 0xC0: stores it at 0x5CC, passes it with the flag at 0x5C8 to the
// interface 0x140689120 returns (slot 12), then to 0x1406B6580 for the object at 0x690.

struct Object_00000001406B6580;
void sub_00000001406B6580(Object_00000001406B6580* pThis, float fRatio, bool bFlag);   // 0x00000001406B6580

struct Target_0000000140CFA0E0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void SetValue(float fValue, bool bFlag);    // slot 12 (0x60)
};

struct Component_0000000140CFA0E0
{
    char pad000[0x5C8];
    bool b5C8;                                  // 0x5C8
    float f5CC;                                 // 0x5CC
    char pad5D0[0x690 - 0x5D0];
    Object_00000001406B6580* p690;              // 0x690
};

Target_0000000140CFA0E0* sub_0000000140689120(Component_0000000140CFA0E0* pComponent);   // 0x0000000140689120

struct Object_0000000140CFA0E0
{
    char pad00[0xC0];
    Component_0000000140CFA0E0* pComponent;     // 0xC0
};

// 0x0000000140CFA0E0
void sub_0000000140CFA0E0(Object_0000000140CFA0E0* pThis, float fValue)
{
    Component_0000000140CFA0E0* pComponent = pThis->pComponent;
    if (!pComponent)
        return;
    Target_0000000140CFA0E0* pTarget = sub_0000000140689120(pComponent);
    if (!pTarget)
        return;
    pComponent->f5CC = fValue;
    pTarget->SetValue(fValue, pComponent->b5C8);
    sub_00000001406B6580(pComponent->p690, pComponent->f5CC, false);
}
