// 0x0000000140A74320  PopcornFX object: the entry nIndex of its class description's table, handed to 0x140AA4000
// D2R-only (PopcornFX runtime). Virtual slot 5 returns the object's class description; its table at +0x30 holds
// one pointer per index.

struct PopcornFXClassDesc140A74320
{
    char _unk0x00[0x30];
    void** ppEntries;                                  // +0x30
};

struct PopcornFXObject140A74320
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual PopcornFXClassDesc140A74320* GetClassDesc();   // slot 5
};

void sub_0000000140AA4000(void* pEntry, PopcornFXObject140A74320* pObject);   // 0x0000000140AA4000

// 0x0000000140A74320
void sub_0000000140A74320(PopcornFXObject140A74320* pObject, unsigned int nIndex)
{
    void* const tArg1 = pObject->GetClassDesc()->ppEntries[nIndex];
    sub_0000000140AA4000(tArg1, pObject);
}
