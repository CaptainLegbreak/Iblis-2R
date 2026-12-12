struct sub_00000001407FEB40_Object
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(int nArg);
};

// 0x00000001407FEB40
void sub_00000001407FEB40(void* pThis, sub_00000001407FEB40_Object* pObject, int nArg)
{
    pObject->Slot2(nArg);
}
