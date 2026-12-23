// iblis: std:c++17
struct Panel_140CEC490;
struct Widget;
struct Object1_140CF0AB0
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
void sub_0000000140CEC490(Panel_140CEC490* pThis);   // 0x0000000140CEC490
Widget * UI_FindDescendantByName(Widget *, char const *);   // 0x0000000140667600
long long sub_00000001406C5290();   // 0x00000001406C5290
// iblis: differs this caller uses the value it leaves
long long sub_0000000140681A50();   // 0x0000000140681A50
// iblis: differs this caller uses the value it leaves
extern const char g_000000014171EA38[];   // 0x000000014171EA38
long long sub_000000014066C0A0();   // 0x000000014066C0A0
// iblis: differs this caller uses the value it leaves

// Lifted from the image's own code with Ghidra's decompiler, its shape then found by search: names and types are inferred.
// 0x0000000140CF0AB0
void sub_0000000140CF0AB0(void* pObject)
{
    long long *pValue1;
    long long nValue1;
    long long pValue2;

    sub_0000000140CEC490((Panel_140CEC490 *)pObject);
    pValue1 = (long long *)(UI_FindDescendantByName((Widget *)pObject, (char const *)((void *)"ProfileDropdown")));
    if (pValue1 != nullptr)
    {
        nValue1 = sub_00000001406C5290();
        for (pValue2 = ((Object1_140CF0AB0 *)pValue1)->Slot11(); pValue2 != 0; pValue2 = *(long long *)(pValue2 + 0x10))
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
        nValue1 = sub_0000000140681A50();
        for (pValue2 = ((Object1_140CF0AB0 *)pValue1)->Slot11(); pValue2 != 0; pValue2 = *(long long *)(pValue2 + 0x10))
        {
            if (pValue2 == nValue1)
                goto Label_140CF0B48;
        }
    }
    pValue1 = nullptr;
Label_140CF0B48:
    *(long long **)((long long)pObject + 0x1b8) = pValue1;
    pValue1 = (long long *)(UI_FindDescendantByName((Widget *)pObject, (char const *)((void *)g_000000014171EA38)));
    if (pValue1 != nullptr)
    {
        nValue1 = sub_000000014066C0A0();
        for (pValue2 = ((Object1_140CF0AB0 *)pValue1)->Slot11(); pValue2 != 0; pValue2 = *(long long *)(pValue2 + 0x10))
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
