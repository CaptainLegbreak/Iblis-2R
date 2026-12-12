struct D2Object140A5C828Strc
{
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual0A();
    virtual void Virtual0B();
    virtual void Virtual0C();
    virtual void Virtual0D();
    virtual void Virtual0E();
    virtual void Virtual0F();
    virtual void Virtual10();
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    virtual void Virtual15();
    virtual void Virtual16();
    virtual void Virtual17();
    virtual void Virtual18();
    virtual void Virtual19();
};

// Calls virtual function 25 of its object argument (likely a compiler ??_9 vcall thunk).
// 0x0000000140A5C828
void sub_0000000140A5C828(D2Object140A5C828Strc* pObject)
{
    pObject->Virtual19();
}

typedef void (D2Object140A5C828Strc::*PMF)();
// 0x0000000140000000
PMF GetPmf()
{
    return &D2Object140A5C828Strc::Virtual19;
}
