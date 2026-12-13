struct Unk140AEA630
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Send(void* pArg1, void* pArg2, int nIndex, int nFlags, void* pArg3);   // +0x90
};

// 0x0000000140AEA630
void sub_0000000140AEA630(Unk140AEA630* pThis, void* pArg1, void* pArg2, void* pArg3)
{
    pThis->Send(pArg1, pArg2, -1, 0, pArg3);
}
