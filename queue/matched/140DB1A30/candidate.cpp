class Child_0000000140DB1A30
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int Apply(void* pArg1, void* pArg2, bool bFlag);
};

struct Group_0000000140DB1A30
{
    char pad0[0xC0];
    int nChildren;
    char padC4[4];
    Child_0000000140DB1A30* apChildren[1];
};

// Passes the call on to every child and returns the last child's result (0 when there are none).
// 0x0000000140DB1A30
int sub_0000000140DB1A30(Group_0000000140DB1A30* pThis, void* pArg1, void* pArg2, bool bFlag)
{
    int nResult = 0;
    for (int i = 0; i < pThis->nChildren; ++i)
        nResult = pThis->apChildren[i]->Apply(pArg1, pArg2, bFlag);
    return nResult;
}
