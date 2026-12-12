// Asks the object's source (at +0x30) for one value through its seventeenth virtual and returns it.

struct sub_0000000140A35D40_Source
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void GetValue(unsigned long long* pValue);
};

struct sub_0000000140A35D40_Object
{
    char _unk0x00[0x30];
    sub_0000000140A35D40_Source* pSource;            // +0x30
};

// 0x0000000140A35D40
unsigned long long sub_0000000140A35D40(sub_0000000140A35D40_Object* pObject)
{
    unsigned long long nValue;
    pObject->pSource->GetValue(&nValue);
    return nValue;
}
