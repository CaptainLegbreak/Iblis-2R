// iblis: std:c++17
struct Panel_140C6B980;
struct Widget;
struct Object1_140C61D60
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
    virtual long long Slot11();
};
void sub_0000000140C6B980(Panel_140C6B980* pThis);   // 0x0000000140C6B980
Widget * UI_FindDescendantByName(Widget *, char const *);   // 0x00000001405F7CC0
long long sub_00000001406063D0();   // 0x00000001406063D0
// iblis: differs this caller uses the value it leaves
long long sub_00000001406120A0();   // 0x00000001406120A0
// iblis: differs this caller uses the value it leaves
long long sub_00000001405FC760();   // 0x00000001405FC760
// iblis: differs this caller uses the value it leaves

// Lifted from the image's own code with Ghidra's decompiler, its shape then found by search: names and types are inferred.
// 0x0000000140C61D60
void sub_0000000140C61D60(void* pObject)
{
    long long *pValue1;
    long long nValue1;
    long long pValue2;

    sub_0000000140C6B980((Panel_140C6B980 *)pObject);
    pValue1 = (long long *)(UI_FindDescendantByName((Widget *)pObject, (char const *)((void *)"RenameProfileLabel")));
    if (pValue1 != nullptr)
    {
        nValue1 = sub_00000001406063D0();
        for (pValue2 = ((Object1_140C61D60 *)pValue1)->Slot11(); pValue2 != 0; pValue2 = *(long long *)(pValue2 + 0x10))
        {
            if (pValue2 == nValue1)
                goto Label_140CF0B04;
        }
    }
    pValue1 = nullptr;
Label_140CF0B04:
    *(long long **)((long long)pObject + 0x1b0) = pValue1;
    pValue1 = (long long *)(UI_FindDescendantByName((Widget *)pObject, (char const *)((void *)"ProfileNameInput")));
    if (pValue1 != nullptr)
    {
        nValue1 = sub_00000001406120A0();
        for (pValue2 = ((Object1_140C61D60 *)pValue1)->Slot11(); pValue2 != 0; pValue2 = *(long long *)(pValue2 + 0x10))
        {
            if (pValue2 == nValue1)
                goto Label_140CF0B48;
        }
    }
    pValue1 = nullptr;
Label_140CF0B48:
    *(long long **)((long long)pObject + 0x1b8) = pValue1;
    pValue1 = (long long *)(UI_FindDescendantByName((Widget *)pObject, (char const *)((void *)"Confirm")));
    if (pValue1 != nullptr)
    {
        nValue1 = sub_00000001405FC760();
        for (pValue2 = ((Object1_140C61D60 *)pValue1)->Slot11(); pValue2 != 0; pValue2 = *(long long *)(pValue2 + 0x10))
        {
            if (pValue2 == nValue1)
            {
                *(long long **)((long long)pObject + 0x1c0) = pValue1;
                return;
            }
        }
    }
    *(long long *)((long long)pObject + 0x1c0) = 0;
}
