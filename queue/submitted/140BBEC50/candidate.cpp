struct D2Object140BBEC50Strc
{
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
};

// Takes the object out of its owner slot and calls its slot-2 virtual (release/destroy) on it.
// 0x0000000140BBEC50
void sub_0000000140BBEC50(D2Object140BBEC50Strc** ppObject)
{
    D2Object140BBEC50Strc* pObject = *ppObject;
    *ppObject = nullptr;
    pObject->Virtual02();
}
