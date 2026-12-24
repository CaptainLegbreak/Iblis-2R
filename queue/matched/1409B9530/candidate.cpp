// A secondary-base thunk: settles the full object first, then has the device bind the item's address with the given value, and tracks the item's resource when it holds data.
struct Resource_1409BC690
{
    void* pVtable;
    void* pData;                            // 0x08
};
struct Item_1409B9530
{
    char unk0x00[0x08];
    void* pAddress;                         // 0x08
    char unk0x10[0x60 - 0x10];
    Resource_1409BC690* pRef;                     // 0x60
};
struct Device_1409B9530
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24();
    virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28(); virtual void Slot29();
    virtual void Slot30(); virtual void Slot31(); virtual void Slot32(); virtual void Slot33(); virtual void Slot34();
    virtual void Slot35(); virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43(); virtual void Slot44();
    virtual void Slot45(); virtual void Slot46(); virtual void Slot47(); virtual void Slot48(); virtual void Slot49();
    virtual void Slot50(); virtual void Slot51(); virtual void Slot52(); virtual void Slot53(); virtual void Slot54();
    virtual void Slot55(); virtual void Slot56(); virtual void Slot57(); virtual void Slot58();
    virtual void Bind(void* pSlot, int nCount, void* pAddress, unsigned long long nValue, void* pFirst, void* pSecond);   // +0x1D8
};
struct Owner_1409B9530
{
    char unk0x00[0xAE8];
    void* pSlot;                            // 0xAE8
};
struct Object_1409B9530
{
    char unk0x00[0x28];
    Owner_1409B9530* pOwner;                      // 0x28
    Device_1409B9530* pDevice;                    // 0x30
    char unk0x38[0x58 - 0x38];
    void* pTracker;                         // 0x58
};

struct Owner_1409C5910;
void sub_00000001409C5910(Owner_1409C5910* pOwner);   // 0x00000001409C5910
void sub_00000001409ABE20(void* pTracker, Resource_1409BC690* pRef);   // 0x00000001409ABE20

// 0x00000001409B9530
void sub_00000001409B9530(void* pBase, Item_1409B9530* pItem, unsigned int nValue)
{
    Object_1409B9530* pThis = (Object_1409B9530*)((char*)pBase - 0x20);
    sub_00000001409C5910((Owner_1409C5910*)pThis);
    pThis->pDevice->Bind(pThis->pOwner->pSlot, 1, pItem->pAddress, nValue, 0, 0);
    Resource_1409BC690* pRef = pItem->pRef;
    if (pRef && pRef->pData)
        sub_00000001409ABE20(pThis->pTracker, pRef);
}
