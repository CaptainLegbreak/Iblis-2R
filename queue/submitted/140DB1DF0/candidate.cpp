struct Child_140DB1DF0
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
    virtual void Slot10();
    virtual int Apply(int nValue);
};

struct Group_140DB1DF0
{
    char aPad00[0xC0];
    int nChildren;                          // 0xC0
    char aPadC4[4];
    Child_140DB1DF0* aChildren[1];          // 0xC8

    int ApplyAll(int nValue);
};

// Passes nValue to every child in turn and returns what the last one returned (0 when there are none).
// 0x0000000140DB1DF0
int Group_140DB1DF0::ApplyAll(int nValue)
{
    int nResult = 0;
    for (int i = 0; i < nChildren; ++i)
        nResult = aChildren[i]->Apply(nValue);
    return nResult;
}
