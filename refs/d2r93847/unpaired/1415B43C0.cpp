// 0x00000001415B43C0  unless 0x1415E30F0 (which gets the value too) reports an error, passes the value to the interface at +0x38 (virtual at
// +0x150); always returns 0
// D2R-only.

#define SLOTS10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();

struct sub_00000001415B43C0_InterfaceObject
{
    SLOTS10(SlotA)
    SLOTS10(SlotB)
    SLOTS10(SlotC)
    SLOTS10(SlotD)
    virtual void SlotE0();
    virtual void SlotE1();
    virtual void SetValue(int nValue);                 // +0x150
};

struct sub_00000001415B43C0_Object
{
    char _unk0x00[0x38];
    sub_00000001415B43C0_InterfaceObject* pInterface;  // +0x38
};


int sub_00000001415E30F0(sub_00000001415B43C0_Object* pObject, int nValue);   // 0x00000001415E30F0

// 0x00000001415B43C0
int sub_00000001415B43C0(sub_00000001415B43C0_Object* pObject, int nValue)
{
    if (sub_00000001415E30F0(pObject, nValue) == 0)
    {
        pObject->pInterface->SetValue(nValue);
    }
    return 0;
}
