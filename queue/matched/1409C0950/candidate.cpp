struct Sink_1409C0950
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
    virtual void Slot16();
    virtual void Connect(void* pTarget, void* pSource);
};

struct Port_1409C0950
{
    char pad0[0x8];
    void* pHandle;          // 0x08
};

struct Link_1409C0950
{
    char pad0[0x30];
    Sink_1409C0950* pSink;  // 0x30
    char pad38[0x40 - 0x38];
    void* pPending;         // 0x40
};

void sub_00000001409C5EB0(void* pLink);   // 0x00000001409C5EB0

// 0x00000001409C0950
void sub_00000001409C0950(Link_1409C0950* pLink, Port_1409C0950* pSource, Port_1409C0950* pTarget)
{
    if (pLink->pPending)
        sub_00000001409C5EB0(pLink);
    pLink->pSink->Connect(pTarget->pHandle, pSource->pHandle);
}
