struct Sink_141381EB0
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* pArg) = 0;
};

struct Owner_141381EB0
{
    char _pad000[0x20];
    Sink_141381EB0* pSink;      // 0x20
    char _pad028[0x2F1 - 0x28];
    bool bFlag;                 // 0x2F1
    char _pad2F2[0x308 - 0x2F2];
    void* pArg;                 // 0x308
    char _pad310[0x320 - 0x310];
    int nState;                 // 0x320
};

// 0x0000000141381EB0
void sub_0000000141381EB0(Owner_141381EB0* pOwner)
{
    pOwner->bFlag = false;
    pOwner->pSink->Slot4(pOwner->pArg);
    pOwner->nState = 0;
}
