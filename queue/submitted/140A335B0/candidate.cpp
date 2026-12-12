struct Sink_140A335B0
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

struct Port_140A335B0
{
    char pad0[0x8];
    void* pHandle;          // 0x08
};

struct Link_140A335B0
{
    char pad0[0x30];
    Sink_140A335B0* pSink;  // 0x30
    char pad38[0x40 - 0x38];
    void* pPending;         // 0x40
};

void sub_0000000140A38BA0(Link_140A335B0* pLink);   // 0x0000000140A38BA0

// 0x0000000140A335B0
void sub_0000000140A335B0(Link_140A335B0* pLink, Port_140A335B0* pSource, Port_140A335B0* pTarget)
{
    if (pLink->pPending)
        sub_0000000140A38BA0(pLink);
    pLink->pSink->Connect(pTarget->pHandle, pSource->pHandle);
}
