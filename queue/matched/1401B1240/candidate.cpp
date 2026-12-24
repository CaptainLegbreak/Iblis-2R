// A virtual forwarder: runs 0x140604100 on the object, then tail-calls its virtual at slot 28 (vtable +0xE0).
struct sub_00000001401B1240_Object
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
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
};

void sub_0000000140604100(sub_00000001401B1240_Object* pObject);   // 0x0000000140604100

// 0x00000001401B1240
void sub_00000001401B1240(sub_00000001401B1240_Object* pObject)
{
    sub_0000000140604100(pObject);
    pObject->Slot28();
}
