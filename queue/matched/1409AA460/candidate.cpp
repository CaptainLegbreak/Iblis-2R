// Runs the step at slot 0x90, then asks slot 0x98 for the result; falls back to 0x1409AAF30 when it reports none.
struct Result_1409AA460
{
    Result_1409AA460() : bOk(false), nValue(0) {}
    bool bOk;                               // 0x00
    int nValue;                             // 0x04
};

class Object_1409AA460
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Prepare();                                   // 0x90
    virtual Result_1409AA460 Query(bool bFlag);               // 0x98

    Result_1409AA460 sub_00000001409AAF30();   // 0x00000001409AAF30
    Result_1409AA460 sub_00000001409AA460(bool bFlag);
};

// 0x00000001409AA460
Result_1409AA460 Object_1409AA460::sub_00000001409AA460(bool bFlag)
{
    Prepare();
    Result_1409AA460 tResult = Query(bFlag);
    if (tResult.bOk)
        return tResult;
    return sub_00000001409AAF30();
}
