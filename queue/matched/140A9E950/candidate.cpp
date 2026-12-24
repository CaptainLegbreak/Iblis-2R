struct Source_140A9E950
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(void* pTarget);
};

struct Target_140A9E950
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
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual int Slot16(int nId, void* pArg);
};

struct Binding_140A9E950
{
    char _pad00[0x0C];
    int nHandle;                    // 0x0C
    char _pad10[0x04];
    int nId;                        // 0x14
    Source_140A9E950* pSource;      // 0x18

    void sub_0000000140A9E950(Target_140A9E950* pTarget);
};

// 0x0000000140A9E950
void Binding_140A9E950::sub_0000000140A9E950(Target_140A9E950* pTarget)
{
    pSource->Slot4(pTarget);
    nHandle = pTarget->Slot16(nId, nullptr);
}
