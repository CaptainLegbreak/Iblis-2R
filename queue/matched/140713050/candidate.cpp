struct sub_0000000140713050_Object
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void CopyFrom(sub_0000000140713050_Object* pOther);
};

// 0x0000000140713050
void sub_0000000140713050(sub_0000000140713050_Object* pObject, sub_0000000140713050_Object* pOther)
{
    if (pOther == pObject)
    {
        return;
    }

    pObject->Clear();
    pObject->CopyFrom(pOther);
}
