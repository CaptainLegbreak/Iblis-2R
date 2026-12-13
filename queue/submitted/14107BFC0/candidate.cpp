class Object_14107BFC0
{
public:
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
    virtual bool Apply(void* pFirst, void* pSecond, void* pThird);   // 0x60
    virtual bool CanApply();                                         // 0x68
};

// Applies the change when the object allows it; false when it does not or the change fails.
// 0x000000014107BFC0
bool sub_000000014107BFC0(Object_14107BFC0* pObject, void* pFirst, void* pSecond, void* pUnused, void* pThird)
{
    return pObject->CanApply() && pObject->Apply(pFirst, pSecond, pThird);
}
