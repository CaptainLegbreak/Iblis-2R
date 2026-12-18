// 0x0000000141808D80  true when 0x141AF0240 accepts the object and its virtual slot 4 agrees
// D2R-only (bgs-sdk area, unidentified class).

struct sub_0000000141808D80_Object
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool Slot4();
};

bool sub_0000000141AF0240(sub_0000000141808D80_Object* pObject);   // 0x0000000141AF0240

// 0x0000000141808D80
bool sub_0000000141808D80(sub_0000000141808D80_Object* pObject)
{
    return sub_0000000141AF0240(pObject) && pObject->Slot4();
}
