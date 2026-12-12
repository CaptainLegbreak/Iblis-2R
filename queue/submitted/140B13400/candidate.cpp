struct D2Member140B13400Strc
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
    virtual void Virtual1A();
    virtual void Virtual1B();
};

struct D2Object140B13400Strc
{
    void* p0;                           // 0x00
    D2Member140B13400Strc tMember;      // 0x08
};

void sub_0000000140AED900(D2Member140B13400Strc* pMember);   // 0x0000000140AED900

// 0x0000000140B13400
void sub_0000000140B13400(D2Object140B13400Strc* pObject)
{
    sub_0000000140AED900(&pObject->tMember);
    pObject->tMember.Virtual1B();
}
