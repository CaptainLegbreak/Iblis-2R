struct Interface_1409A1C20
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
    virtual void Write(void* pTarget, void* pUnused1, void* pUnused2, int nCount, void* pData);   // 0x100
};

struct Context_1409A1C20
{
    char pad00[0x10];
    Interface_1409A1C20* pInterface;        // 0x10
};

struct Block_1409A1C20
{
    char pad00[0x10];
    char aData[1];                          // 0x10
};

struct Source_1409A1C20
{
    char pad00[0xF8];
    void* pValue;                           // 0xF8
};

struct Slot_1409A1C20
{
    void* pValue;                           // 0x00
    char pad08[0xA8];
};

struct Pair_1409A1C20
{
    void* pFirst;
    void* pSecond;
};

struct Owner_1409A1C20
{
    char pad00[0x10];
    Block_1409A1C20* pBlock10;              // 0x10
    char pad18[0x10];
    Slot_1409A1C20 aSlots[6];               // 0x28
    char pad448[0x50];
    void* pTarget498;                       // 0x498
    void* pTarget4A0;                       // 0x4A0
    void* aTargets[6];                      // 0x4A8
    char pad4D8[0x10];
    Block_1409A1C20* pBlock4E8;             // 0x4E8
    char pad4F0[0x38];
    Source_1409A1C20* pSource;              // 0x528
};

// Writes the two blocks' data and then, for each of the six slots, its value paired with the source's value to the
// matching targets.
// 0x00000001409A1C20
void sub_00000001409A1C20(Owner_1409A1C20* pOwner, Context_1409A1C20* pContext)
{
    pContext->pInterface->Write(pOwner->pTarget498, nullptr, nullptr, 1, pOwner->pBlock4E8->aData);
    pContext->pInterface->Write(pOwner->pTarget4A0, nullptr, nullptr, 1, pOwner->pBlock10->aData);
    for (int i = 0; i < 6; ++i)
    {
        Pair_1409A1C20 tPair;
        tPair.pFirst = pOwner->aSlots[i].pValue;
        tPair.pSecond = pOwner->pSource->pValue;
        pContext->pInterface->Write(pOwner->aTargets[i], nullptr, nullptr, 2, &tPair);
    }
}
