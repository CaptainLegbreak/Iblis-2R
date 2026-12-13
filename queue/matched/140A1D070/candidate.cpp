// Runs the step at slot 0x90, then asks slot 0x98 for the result; falls back to 0x140A1DB40 when it reports none.
struct Result_140A1D070
{
    Result_140A1D070() : bOk(false), nValue(0) {}
    bool bOk;                               // 0x00
    int nValue;                             // 0x04
};

class Object_140A1D070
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
    virtual Result_140A1D070 Query(bool bFlag);               // 0x98

    Result_140A1D070 sub_0000000140A1DB40();   // 0x0000000140A1DB40
    Result_140A1D070 sub_0000000140A1D070(bool bFlag);
};

// 0x0000000140A1D070
Result_140A1D070 Object_140A1D070::sub_0000000140A1D070(bool bFlag)
{
    Prepare();
    Result_140A1D070 tResult = Query(bFlag);
    if (tResult.bOk)
        return tResult;
    return sub_0000000140A1DB40();
}
