struct Target_0000000140A2C340
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13();
    virtual void Apply(int nA, int nB, int nC);
};

struct Owner_0000000140A2C340
{
    char aPad[0x30];
    Target_0000000140A2C340* pTarget;  // 0x30
};

void sub_0000000140A38B30(Owner_0000000140A2C340* pOwner, int nA, int nB, int nC);   // 0x0000000140A38B30

// 0x0000000140A2C340
int sub_0000000140A2C340(Owner_0000000140A2C340* pOwner, int nA, int nB, int nC)
{
    sub_0000000140A38B30(pOwner, nA, nB, nC);
    pOwner->pTarget->Apply(nA, nB, nC);
    return -1;
}
