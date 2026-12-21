typedef unsigned char uint8_t;

struct Record_14009A8A0
{
    char pad0[0x30];
    short wUnk30;                               // 0x30
};

struct Controller_140CB9170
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
};

struct RecipeItem_140CB9170
{
    char pad0[0x34];
    unsigned char nKey;                         // 0x34
    char pad1[0x1e8 - 0x35];
};

struct Object_140CB9170
{
    char pad0[0x1a8];
    Controller_140CB9170* pController;          // 0x1a8
    char pad1b0[0x58];
    RecipeItem_140CB9170* pItems;               // 0x208
    unsigned long long nItems;                  // 0x210
    void Method140CB9170(void* pUnused, int nId);
};

extern unsigned char g_0000000141D67CD0;   // 0x0000000141D67CD0
Record_14009A8A0* sub_000000014009A8A0(uint8_t nVersion, int nId);   // 0x000000014009A8A0
void sub_0000000140D18210(void* pField, int nValue);   // 0x0000000140D18210
void sub_00000001406B1890(void* pOwner, int nIndex, void* pArg1, void* pArg2);   // 0x00000001406B1890

// 0x0000000140CB9170
void sub_0000000140CB9170(Object_140CB9170* pObject, short pUnused, int nId)
{
    Record_14009A8A0* pRecord = sub_000000014009A8A0(g_0000000141D67CD0, nId);
    int nKey = pRecord->wUnk30;
    sub_0000000140D18210(&pObject->pItems, (unsigned char)nKey);
    pObject->pController->Slot23();
    unsigned long long nCount = pObject->nItems;
    int i = 0;
    for (; i < nCount; ++i)
    {
        if (pObject->pItems[i].nKey == nKey)
            break;
    }
    if ((unsigned long long)i == nCount)
        return;
    sub_00000001406B1890(pObject->pController, i, nullptr, nullptr);
}
