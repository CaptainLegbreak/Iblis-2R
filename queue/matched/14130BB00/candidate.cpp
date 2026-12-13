struct sub_000000014130BB00_Object
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3(void* pArg1, void* pArg2, void* pArg3);
};

// 0x000000014130BB00
void sub_000000014130BB00(sub_000000014130BB00_Object* pObject, void* pArg1, void* pArg2, void* pUnused1, void* pUnused2, void* pArg3)
{
    pObject->Slot3(pArg1, pArg2, pArg3);
}
