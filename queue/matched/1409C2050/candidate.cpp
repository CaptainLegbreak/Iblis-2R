struct Target_1409C2050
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
    virtual void Apply(int nIndex, void* pValue);
};

struct Source_1409C2050
{
    char pad00[0x20];
    void* pValue;   // 0x20
};

struct Owner_1409C2050
{
    char pad00[0x30];
    Target_1409C2050* pTarget;   // 0x30
    char pad38[0x8];
    void* pPending;       // 0x40
};

void sub_00000001409C5EB0(void* pThis);   // 0x00000001409C5EB0

// Flushes pending work, then forwards the source's value to the target.
// 0x00000001409C2050
void sub_00000001409C2050(Owner_1409C2050* pOwner, int nIndex, Source_1409C2050* pSource)
{
    if (pOwner->pPending)
        sub_00000001409C5EB0(pOwner);
    pOwner->pTarget->Apply(nIndex, pSource->pValue);
}
