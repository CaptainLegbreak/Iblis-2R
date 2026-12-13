// Handles a named request: when the name is non-empty and the object accepts it (slot 8), looks the name up in the
// table at +0x50; on a hit, processes the entry and refreshes the object. Returns 1 when handled.
struct Entry_140238C50;
struct Object_140238C50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual int IsReady();                      // 0x40
    char aUnk08[0x48];
    char tTable[1];                             // 0x50
};

Entry_140238C50* sub_00000001402395A0(void* pTable, const char* szName);   // 0x00000001402395A0
void sub_0000000140239990(void* pTable, Entry_140238C50* pEntry);   // 0x0000000140239990
void sub_0000000140239470(Object_140238C50* pObject);   // 0x0000000140239470

// 0x0000000140238C50
int sub_0000000140238C50(Object_140238C50* pObject, const char* szName)
{
    if (!szName || !*szName || !pObject->IsReady())
        return 0;
    Entry_140238C50* pEntry = sub_00000001402395A0(pObject->tTable, szName);
    if (!pEntry)
        return 0;
    sub_0000000140239990(pObject->tTable, pEntry);
    sub_0000000140239470(pObject);
    return 1;
}
