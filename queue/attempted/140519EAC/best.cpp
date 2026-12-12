struct D2Object140519EACStrc
{
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
};

// Calls virtual function 4 of its object argument.
// 0x0000000140519EAC
void sub_0000000140519EAC(D2Object140519EACStrc* pObject)
{
    pObject->Virtual04();
}
