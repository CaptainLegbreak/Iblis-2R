struct Node_140238C50;
Node_140238C50* sub_00000001402395A0(void* pTable, const char* pszName);   // 0x00000001402395A0
// iblis: differs this unit's own view of the types; same registers and sizes
bool sub_0000000140239990(void* pUnit, Node_140238C50* pNode);   // 0x0000000140239990
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_0000000140239470(void* pUnit);   // 0x0000000140239470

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
    virtual int IsReady();                  // vtable slot 0x40

    char unk0x08[0x50 - 0x08];
    char aTable[1];                         // 0x50
};

// Removes the entry with the given name, when the object is ready and has it. Returns whether it did.
// 0x0000000140238C50
int sub_0000000140238C50(Object_140238C50* pObject, const char* pszName)
{
    if (!pszName || !*pszName || !pObject->IsReady())
        return 0;
    Node_140238C50* pNode = sub_00000001402395A0(pObject->aTable, pszName);
    if (!pNode)
        return 0;
    sub_0000000140239990(pObject, pNode);
    sub_0000000140239470(pObject);
    return 1;
}
