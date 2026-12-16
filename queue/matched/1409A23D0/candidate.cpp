struct Value_1409A23D0;

struct Target_1409A23D0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Set(void* pKey, void* pArg1, void* pArg2, int nCount, Value_1409A23D0** ppValue);
};

struct Context_1409A23D0
{
    char pad0x00[0x10];
    Target_1409A23D0* pTarget;                  // 0x10
};

struct Entry_1409A23D0
{
    void* p00;                                  // 0x00
    Value_1409A23D0* pValue;                    // 0x08
    char pad0x10[0x18];
};

struct First_1409A23D0
{
    char pad0x00[0x10];
    Value_1409A23D0* pValue;                    // 0x10
};

struct List_1409A23D0
{
    char pad0x00[0x30];
    Entry_1409A23D0* pEntries;                  // 0x30
};

struct Owner_1409A23D0
{
    char pad0x00[0x40];
    void* apKeys[8];                            // 0x40
    First_1409A23D0* pFirst;                    // 0x80
    List_1409A23D0* pList;                      // 0x88
};

// Hands the target the owner's eight keys, each with its value slot: the first from pFirst, the rest from the list.
// 0x00000001409A23D0
void sub_00000001409A23D0(Owner_1409A23D0* pOwner, Context_1409A23D0* pContext)
{
    unsigned int n = 0;
    for (unsigned long long i = n; n < 8; ++n, ++i)
    {
        if (i == 0)
            pContext->pTarget->Set(pOwner->apKeys[i], nullptr, nullptr, 1, &pOwner->pFirst->pValue);
        else
            pContext->pTarget->Set(pOwner->apKeys[i], nullptr, nullptr, 1, &pOwner->pList->pEntries[n - 1].pValue);
    }
}
