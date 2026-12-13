// Calls virtual slot 40 (+0x140) of pTarget nCount times, stepping the offset by 16 each call.
struct Iface140A60940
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
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40(void* pData, int nOffset);
};

// 0x0000000140A60940
void sub_0000000140A60940(void* pThis, Iface140A60940* pTarget, void* pData, int nOffset, unsigned int nCount)
{
    for (unsigned int i = 0; i < nCount; ++i)
    {
        pTarget->Slot40(pData, nOffset);
        nOffset += 16;
    }
}
