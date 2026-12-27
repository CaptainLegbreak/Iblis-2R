// The Debug build's source for this function (Iblis-2R-Debug 0x143F16B60) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#define BC_VERIFIED(expr, text) ((bool)(expr))
#define BC_ASSERT(...) ((void)0)
struct VerifySite
{
    const char* szFile;
    int nLine;
    const char* szMessage;
    const char* szTitle;
    const char* szExpression;
    unsigned char nKind;
};

struct Object_143F16B60;
struct Object_143F16B60_1;
struct Object_143F16B60_2;
struct Object_143F16B60_3;
struct Object_143F16B60_3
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
    virtual void Slot10(bool);
};
struct Object_143F16B60_2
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
    virtual void Slot9(bool);
    virtual void Slot10(bool);
};
struct Object_143F16B60_1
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
    virtual void Slot9(bool);
    virtual void Slot10(bool);
};
struct Object_143F16B60
{
    void sub_0000000143F16B60(unsigned char nArg2, bool nArg3);
    char _unk0x00[0x188];
    Object_143F16B60_3* m_noRulesTextWidget;// 0x188
    char _unk0x190[0x8];
    Object_143F16B60_1* m_ruleButtonContainer;// 0x198
    Object_143F16B60_2* m_ruleListContainer;// 0x1A0
};

// 0x0000000140C4E010
void Object_143F16B60::sub_0000000143F16B60(unsigned char nArg2, bool nArg3)
{
    if (BC_VERIFIED(m_ruleButtonContainer && m_ruleListContainer && m_noRulesTextWidget, "m_ruleButtonContainer && m_ruleListContainer && m_noRulesTextWidget"))
    {
        this->m_ruleButtonContainer->Slot9(*(bool*)&nArg2);
        this->m_ruleButtonContainer->Slot10(*(bool*)&nArg2);
        this->m_ruleListContainer->Slot9(*(bool*)&nArg3);
        this->m_ruleListContainer->Slot10(*(bool*)&nArg3);
        this->m_noRulesTextWidget->Slot10(!nArg3 ? true : false);
    }
}
