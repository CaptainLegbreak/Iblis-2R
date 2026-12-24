struct D2Object140B44940Strc
{
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
};

// Takes the object out of its owner slot and calls its slot-2 virtual (release/destroy) on it.
// 0x0000000140B44940
void sub_0000000140B44940(D2Object140B44940Strc** ppObject)
{
    D2Object140B44940Strc* pObject = *ppObject;
    *ppObject = nullptr;
    pObject->Virtual02();
}
