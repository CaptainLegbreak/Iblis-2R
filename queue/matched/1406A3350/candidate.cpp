struct sub_00000001406A3350_Object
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
    virtual void CopyFrom(sub_00000001406A3350_Object* pOther);
};

// 0x00000001406A3350
void sub_00000001406A3350(sub_00000001406A3350_Object* pObject, sub_00000001406A3350_Object* pOther)
{
    if (pOther == pObject)
    {
        return;
    }

    pObject->Clear();
    pObject->CopyFrom(pOther);
}
