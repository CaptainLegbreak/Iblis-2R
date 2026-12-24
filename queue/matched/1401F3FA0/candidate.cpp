struct Node_1401F3FA0;
Node_1401F3FA0* sub_00000001401F48F0(void* pTable, const char* pszName);   // 0x00000001401F48F0
// iblis: differs this unit's own view of the types; same registers and sizes
bool sub_00000001401F4CE0(void* pUnit, Node_1401F3FA0* pNode);   // 0x00000001401F4CE0
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_00000001401F47C0(void* pUnit);   // 0x00000001401F47C0

struct Object_1401F3FA0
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
// 0x00000001401F3FA0
int sub_00000001401F3FA0(Object_1401F3FA0* pObject, const char* pszName)
{
    if (!pszName || !*pszName || !pObject->IsReady())
        return 0;
    Node_1401F3FA0* pNode = sub_00000001401F48F0(pObject->aTable, pszName);
    if (!pNode)
        return 0;
    sub_00000001401F4CE0(pObject, pNode);
    sub_00000001401F47C0(pObject);
    return 1;
}
