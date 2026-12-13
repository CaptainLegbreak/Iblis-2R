struct D2Object140D60240Strc
{
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08(bool bDelete);
    virtual void Virtual09();
    virtual void Virtual0A();
    virtual void Virtual0B();
};

// 0x0000000140D60240
void sub_0000000140D60240(D2Object140D60240Strc* pObject)
{
    if (pObject)
    {
        pObject->Virtual0B();
        pObject->Virtual08(true);
    }
}
