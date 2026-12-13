// Calls virtual slot 23 with two zero arguments, then tail-calls virtual slot 4.
class Obj140B17620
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
    virtual void Slot23(int nArg1, int nArg2);
};

// 0x0000000140B17620
void sub_0000000140B17620(Obj140B17620* pThis)
{
    pThis->Slot23(0, 0);
    pThis->Slot4();
}
